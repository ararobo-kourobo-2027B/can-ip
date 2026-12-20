/**
 * @file can-ip-client.cpp
 * @author your name (you@domain.com)
 * @brief
 * @version 0.1
 * @date 2026-12-09
 *
 * @copyright Copyright (c) 2026
 *
 */

#include "can-ip-client.hpp"
#include "can-ip-config.hpp"
#include "nx_packet.h"
#include "tx_api.h"

#include <cstdio>

namespace can_ip {
static TX_SEMAPHORE main_thread_sem{};
static bool timeout_flag{};

static CAN_IP_HandleType *can_bus = nullptr;
static uint32_t frame_id{};
static uint8_t frame_data[PAYLOAD_SIZE]{};
static uint8_t frame_size{};
static bool request_frame{};

static constexpr uint32_t CPC_APP_STACK_SIZE                  = 2048;
static constexpr uint32_t CPC_APP_THREAD_PRIO                 = 9;
static constexpr uint32_t CPC_APP_THREAD_PREEMPTION_THRESHOLD = CPC_APP_THREAD_PRIO;
static constexpr uint32_t CPC_APP_THREAD_TIME_SLICE           = TX_NO_TIME_SLICE;
static constexpr uint32_t CPC_APP_THREAD_AUTO_START           = TX_AUTO_START;

static TX_QUEUE rx_packet_queue{};
static constexpr uint32_t RX_PACKET_QUEUE_MSG_WORDS = TX_16_ULONG;
static ULONG rx_queue_memory[RX_PACKET_QUEUE_MSG_WORDS]{};

static TX_QUEUE rx_filterindex_queue{};
static constexpr uint32_t RX_FILTERINDEX_QUEUE_MSG_WORDS = TX_1_ULONG;
static ULONG rx_filterindex_queue_memory[RX_FILTERINDEX_QUEUE_MSG_WORDS]{};

static can_ip_status_e send(uint8_t *data, uint8_t len, bool frame);
static uint8_t wait_receive(uint16_t timeout, uint8_t *data, uint8_t *len);
static uint32_t dlc_table(uint8_t len);
static VOID cpc_main_thread(ULONG thread_input);

VOID cpc_main_thread(ULONG thread_input) {
  // init
  HAL_Delay(100);
  // wait for waking other board

  // loop
  while (1) {
    tx_semaphore_get(&main_thread_sem, TX_WAIT_FOREVER);
  };
}

can_ip_status_e send(uint8_t *data, uint8_t len, can_frame_e frame) {
  static CAN_IP_TxHeaderTypeDef txheader;

  if (can_bus == nullptr) {
    return can_ip_status_e::CAN_IP_ERROR;
  }

  if (CAN_IP_GetTxFifoFreeLevel(can_bus) == 0) {
    return can_ip_status_e::CAN_IP_ERROR;
    // over tx buffer
  }

  txheader.Identifier = frame_id;
  if (can_bus->Init.FrameFormat == CAN_IP_FRAME_CLASSIC) {
    txheader.IdType        = CAN_IP_STANDARD_ID;
    txheader.FDFormat      = CAN_IP_CLASSIC_CAN;
    txheader.BitRateSwitch = CAN_IP_BRS_OFF;
  } else if (
      (can_bus->Init.FrameFormat == CAN_IP_FRAME_FD_BRS) ||
      (can_bus->Init.FrameFormat == CAN_IP_FRAME_FD_NO_BRS)
  ) {
    txheader.IdType        = CAN_IP_EXTENDED_ID;
    txheader.FDFormat      = CAN_IP_FD_CAN;
    txheader.BitRateSwitch = CAN_IP_BRS_ON;
  } else {
    return can_ip_status_e::CAN_IP_ERROR;
  }

  if (frame == can_frame_e::DATA_FRAME) {
    txheader.TxFrameType = CAN_IP_DATA_FRAME;
  } else {
    txheader.TxFrameType = CAN_IP_REMOTE_FRAME;
  }

  txheader.DataLength          = dlc_table(frame_size);
  txheader.ErrorStateIndicator = CAN_IP_ESI_ACTIVE;
  txheader.TxEventFifoControl  = CAN_IP_STORE_TX_EVENTS;
  txheader.MessageMarker       = 0;

  if (CAN_IP_AddMessageToTxFifoQ(can_bus, &txheader, frame_data) != HAL_OK) {
    return can_ip_status_e::CAN_IP_ERROR;
  }

  return can_ip_status_e::CAN_IP_SUCCESS;
}

uint8_t wait_receive(uint16_t timeout, uint8_t *data, uint8_t *len) {
  if (tx_queue_receive(&rx_packet_queue, frame_data, timeout) != TX_SUCCESS) {
    return 0xFF;
  }

  static uint8_t filterindex{};
  if (tx_queue_receive(&rx_filterindex_queue, &filterindex, 1) != TX_SUCCESS) {
    return 0xFF;
  }

  return filterindex;
}

can_ip_status_e ip_client::init(CAN_IP_HandleType *can_ip_bus) {
  CHAR *pointer;
  can_bus = can_ip_bus;

  if (tx_byte_pool_create(
          &cpc_app_byte_pool,
          (CHAR *)"CPC App memory pool",
          cpc_byte_pool_buffer,
          CPC_APP_MEM_POOL_SIZE
      ) != TX_SUCCESS) {
    return can_ip_status_e::CAN_IP_ERROR;
  } else {

    if (tx_byte_allocate(&cpc_app_byte_pool, (VOID **)&pointer, CPC_APP_STACK_SIZE, TX_NO_WAIT) !=
        TX_SUCCESS) {
      printf("CPC pool allocate error\n");
      return can_ip_status_e::CAN_IP_ERROR;
    }

    if (tx_thread_create(
            &can_ip_Thread,
            (CHAR *)"CPC Thread",
            cpc_main_thread,
            0,
            pointer,
            CPC_APP_STACK_SIZE,
            CPC_APP_THREAD_PRIO,
            CPC_APP_THREAD_PREEMPTION_THRESHOLD,
            CPC_APP_THREAD_TIME_SLICE,
            CPC_APP_THREAD_AUTO_START
        ) != TX_SUCCESS) {
      printf("CPC thread initializing error\n");
      return can_ip_status_e::CAN_IP_ERROR;
    }
  }

  if (tx_semaphore_create(&main_thread_sem, (CHAR *)"cpc main therad semafo", 0) != TX_SUCCESS) {
    printf("CPC semaphore initializing error\n");
    return can_ip_status_e::CAN_IP_ERROR;
  }

  if (tx_queue_create(
          &rx_packet_queue,
          (CHAR *)"CPC rx packet Queue",
          RX_PACKET_QUEUE_MSG_WORDS,
          rx_queue_memory,
          sizeof(rx_queue_memory)
      ) != TX_SUCCESS) {
  }

  if (tx_queue_create(
          &rx_filterindex_queue,
          (CHAR *)"CPC id index Queue",
          RX_FILTERINDEX_QUEUE_MSG_WORDS,
          rx_filterindex_queue_memory,
          sizeof(rx_filterindex_queue_memory)
      ) != TX_SUCCESS) {
  }

  return can_ip_status_e::CAN_IP_SUCCESS;
}

can_IPv4 ip_client::get_my_ip() {
  can_IPv4 ip = {IPv4_DEFAULT_IP};

  return ip;
}

can_ip_status_e ip_client::create_UDP_socket(can_IPv4 ip, uint32_t port) {
  can_ip_status_e status = can_ip_status_e::CAN_IP_SUCCESS;

  return status;
}

can_ip_status_e ip_client::create_TCP_socket(can_IPv4 ip, uint32_t port) {
  can_ip_status_e status = can_ip_status_e::CAN_IP_SUCCESS;

  return status;
}

can_ip_status_e ip_client::write_data(const uint8_t *data, uint8_t len) {
  can_ip_status_e status = can_ip_status_e::CAN_IP_SUCCESS;

  return status;
}

can_ip_status_e ip_client::send_socket(can_IPv4 ip, uint32_t port) {
  can_ip_status_e status = can_ip_status_e::CAN_IP_SUCCESS;

  return status;
}

can_ip_status_e ip_client::receive_socket() {
  can_ip_status_e status = can_ip_status_e::CAN_IP_SUCCESS;

  return status;
}

uint32_t dlc_table(uint8_t len) {
#ifdef FDCAN1
  if (len <= 8)
    return len;

  if (len <= 12)
    return FDCAN_DLC_BYTES_12;

  if (len <= 16)
    return FDCAN_DLC_BYTES_16;

  if (len <= 20)
    return FDCAN_DLC_BYTES_20;

  if (len <= 24)
    return FDCAN_DLC_BYTES_24;

  if (len <= 32)
    return FDCAN_DLC_BYTES_32;

  if (len <= 48)
    return FDCAN_DLC_BYTES_48;

  return FDCAN_DLC_BYTES_64;
#else
  if (len <= 8) {
    return len;
  } else {
    return CAN_DLC_BYTES_8;
  }
#endif
}

} // namespace can_ip

extern "C" {
void client_TimeoutOccurredCallback(CAN_IP_HandleType *can_ip_bus) {
  if (can_ip_bus == can_ip::can_bus) {
    can_ip::timeout_flag = true;
  }
}

void client_RxFifo0Callback(CAN_IP_HandleType *can_ip_bus, uint32_t RxFifo0ITs) {
  static uint8_t rx_buffer[64]{};
  static CAN_IP_RxHeaderTypeDef rxheader{};

  if (can_ip_bus == can_ip::can_bus) {
    HAL_FDCAN_GetRxMessage(can_ip::can_bus, FDCAN_RX_FIFO0, &rxheader, rx_buffer);

    if (RxFifo0ITs == CAN_IP_IT_RX_FIFO0_NEW_MESSAGE) {
      tx_queue_send(&can_ip::rx_packet_queue, rx_buffer, 1);
      tx_queue_send(&can_ip::rx_filterindex_queue, &rxheader.FilterIndex, 1);

    } else if (RxFifo0ITs == CAN_IP_IT_RX_FIFO0_MESSAGE_LOST) {
    }
  }
}

void client_RxFifo1Callback(CAN_IP_HandleType *can_ip_bus, uint32_t RxFifo1ITs) {
  static uint8_t rx_buffer[64]{};
  static CAN_IP_RxHeaderTypeDef rxheader{};

  if (can_ip_bus == can_ip::can_bus) {
    HAL_FDCAN_GetRxMessage(can_ip::can_bus, FDCAN_RX_FIFO1, &rxheader, rx_buffer);

    if (RxFifo1ITs == CAN_IP_IT_RX_FIFO1_NEW_MESSAGE) {
      tx_queue_send(&can_ip::rx_packet_queue, rx_buffer, 1);
      tx_queue_send(&can_ip::rx_filterindex_queue, &rxheader.FilterIndex, 1);

    } else if (RxFifo1ITs == CAN_IP_IT_RX_FIFO1_MESSAGE_LOST) {
    }
  }
}
}
