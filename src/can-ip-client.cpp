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

#include "nx_packet.h"
#include "tx_api.h"

#include "can-ip.hpp"

#include <cstdio>

namespace can_ip {

static constexpr uint32_t CPC_APP_MEM_POOL_SIZE = 4096;
static __ALIGN_BEGIN UCHAR cpc_byte_pool_buffer[CPC_APP_MEM_POOL_SIZE] __ALIGN_END;
static TX_BYTE_POOL cpc_app_byte_pool{};
static TX_THREAD cpc_Thread{};

static bool timeout_flag{};

static CAN_IP_HandleType *can_bus           = nullptr;
static volatile uint32_t device_ip_addr_ip3 = 0;
static uint32_t frame_id{};
static uint8_t frame_data[PAYLOAD_SIZE]{};
static uint8_t frame_size{};

static constexpr uint32_t CPC_APP_STACK_SIZE                  = 2048;
static constexpr uint32_t CPC_APP_THREAD_PRIO                 = 9;
static constexpr uint32_t CPC_APP_THREAD_PREEMPTION_THRESHOLD = CPC_APP_THREAD_PRIO;
static constexpr uint32_t CPC_APP_THREAD_TIME_SLICE           = TX_NO_TIME_SLICE;
static constexpr uint32_t CPC_APP_THREAD_AUTO_START           = TX_AUTO_START;
static constexpr uint32_t CPC_APP_THREAD_DONT_START           = TX_DONT_START;

static TX_QUEUE rx_packet_queue{};
static constexpr uint32_t RX_FRAME_POOL_COUNT = TX_16_ULONG;
static ULONG rx_queue_memory[RX_FRAME_POOL_COUNT]{};
struct rx_frame_t {
  uint8_t data[64];
  uint32_t len;
  uint32_t id;
};
union rx_frame_u {
  rx_frame_t data;
  uint8_t buffer[sizeof(rx_frame_t)];
};
static ULONG rx_frame_pool_memory
    [RX_FRAME_POOL_COUNT * ((sizeof(rx_frame_t) + sizeof(VOID *) + sizeof(ULONG)))];
static TX_BLOCK_POOL frame_queu{};

static can_ip_status_e send(uint8_t *data, uint8_t len, uint32_t id);
static uint32_t wait_receive(uint8_t *data, uint32_t *id, uint16_t timeout);
static uint32_t dlc_table(uint8_t len);
static VOID cpc_main_thread(ULONG thread_input);
static void rxfifo_callback(CAN_IP_HandleType *can_ip_bus, uint32_t RxFifoITs, uint32_t RxLocation);

/**
 * @brief
 *
 * @param thread_input
 * @return VOID
 */
VOID cpc_main_thread(ULONG thread_input) {

  uint32_t rng_num[2];
  check_ip_frame_t ip_frame;

  while (1) {

    tx_thread_sleep(1000);

    while (HAL_RNG_GenerateRandomNumber(can_ip::rng, &rng_num[0]) != HAL_OK) {
      HAL_Delay(1);
    };
    while (HAL_RNG_GenerateRandomNumber(can_ip::rng, &rng_num[1]) != HAL_OK) {
      HAL_Delay(1);
    };

    ip_frame.MAC[0] = static_cast<uint8_t>((rng_num[0] & 0xFF));
    ip_frame.MAC[1] = static_cast<uint8_t>(((rng_num[0] & 0xFF00) >> 8));
    ip_frame.MAC[2] = static_cast<uint8_t>(((rng_num[0] & 0xFF0000) >> 16));
    ip_frame.MAC[3] = static_cast<uint8_t>((rng_num[1] & 0xFF));
    ip_frame.MAC[4] = static_cast<uint8_t>(((rng_num[1] & 0xFF00) >> 8));
    ip_frame.MAC[5] = static_cast<uint8_t>(((rng_num[1] & 0xFF0000) >> 16));

    for (uint8_t i = 0; i < 6; i++) {
      frame_data[i] = ip_frame.MAC[i];
    } // copy mac addr to data_buffer;

    frame_id   = 0x00;
    frame_size = 6;

    /*
      1Byte | MAC[0]
      2Byte | MAC[1]
      3Byte | MAC[2]
      4Byte | MAC[3]
      5Byte | MAC[4]
      6Byte | MAC[5]
    */

    send(frame_data, frame_size, frame_id);

    can_ip_status_e status;

    uint32_t lasttick;
    lasttick = tx_time_get();

    while (1) {

      frame_size = wait_receive(frame_data, &frame_id, 100);

      if (frame_size == 0x8) {

        status = can_ip_status_e::CAN_IP_SUCCESS;

        for (uint8_t i = 0; i < 6; i++) {
          if (frame_data[i] != ip_frame.MAC[i]) {
            status = can_ip_status_e::CAN_IP_ERROR;
            break;
          }
        } // check rx mac addr

        ip_frame.state =
            static_cast<uint16_t>(frame_data[6]) | (static_cast<uint16_t>(frame_data[7]) << 8);

        if (status == can_ip_status_e::CAN_IP_SUCCESS) {
          if (ip_frame.state == CAN_IP_ACK) {
            status = can_ip_status_e::CAN_IP_SUCCESS;
            break;
          } else if (ip_frame.state == CAN_IP_NAK) {
            status = can_ip_status_e::CAN_IP_ERROR;
            break;
          }
        } // mac status
      } // size 8

      if ((tx_time_get() - lasttick) >= 1000) {
        status = can_ip_status_e::CAN_IP_ERROR;
        break;
      }

    } // while

    if (status == can_ip_status_e::CAN_IP_SUCCESS) {
      device_ip_addr_ip3 =
          static_cast<uint8_t>((frame_id & CAN_IP_ID_IP_MASK) >> CAN_IP_ID_IP_SHIFT);
      break;
    }

  } // while

  frame_data[0] = static_cast<uint8_t>(CAN_IP_ACK & 0xFF);
  frame_data[1] = static_cast<uint8_t>((CAN_IP_ACK & 0xFF00) >> 8);
  frame_size    = 2;
  frame_id      = 0;
  frame_id      = static_cast<uint32_t>(device_ip_addr_ip3 << CAN_IP_ID_IP_SHIFT);
  send(frame_data, frame_size, frame_id);

  while (1) {
    tx_thread_suspend(&cpc_Thread);
  }; // loop
}

/**
 * @brief
 *
 * @param data
 * @param len
 * @param id
 * @return can_ip_status_e
 */
can_ip_status_e send(uint8_t *data, uint8_t len, uint32_t id) {
  static CAN_IP_TxHeaderTypeDef txheader;

  if (CAN_IP_GetTxFifoFreeLevel(can_bus) == 0) {
    return can_ip_status_e::CAN_IP_ERROR;
  } // over tx buffer

  txheader.Identifier = id;
  if (can_bus->Init.FrameFormat == CAN_IP_FRAME_CLASSIC) {
    txheader.IdType   = CAN_IP_STANDARD_ID;
    txheader.FDFormat = CAN_IP_CLASSIC_CAN;
  } else if (
      (can_bus->Init.FrameFormat == CAN_IP_FRAME_FD_BRS) ||
      (can_bus->Init.FrameFormat == CAN_IP_FRAME_FD_NO_BRS)
  ) {
    txheader.IdType   = CAN_IP_EXTENDED_ID;
    txheader.FDFormat = CAN_IP_FD_CAN;
  } else {
    return can_ip_status_e::CAN_IP_ERROR;
  }

  txheader.BitRateSwitch       = CAN_IP_BRS_OFF;
  txheader.TxFrameType         = CAN_IP_DATA_FRAME;
  txheader.DataLength          = dlc_table(len);
  txheader.ErrorStateIndicator = CAN_IP_ESI_ACTIVE;
  txheader.TxEventFifoControl  = CAN_IP_STORE_TX_EVENTS;
  txheader.MessageMarker       = 0;

  if (CAN_IP_AddMessageToTxFifoQ(can_bus, &txheader, data) != HAL_OK) {
    return can_ip_status_e::CAN_IP_ERROR;
  }

  return can_ip_status_e::CAN_IP_SUCCESS;
}

uint32_t wait_receive(uint8_t *data, uint32_t *id, uint16_t timeout) {
  if (tx_queue_receive(&rx_packet_queue, data, timeout) != TX_SUCCESS) {
    return 0xFFFFFFFF;
  }

  return 0;
}

/**
 * @brief
 *
 * @param can_ip_bus
 * @return can_ip_status_e
 */
can_ip_status_e ip_client::init(CAN_IP_HandleType *can_ip_bus) {
  CHAR *pointer;

  if (can_ip_bus == nullptr) {
    return can_ip_status_e::CAN_IP_ERROR;
  }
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
            &cpc_Thread,
            (CHAR *)"CPC Thread",
            cpc_main_thread,
            0,
            pointer,
            CPC_APP_STACK_SIZE,
            CPC_APP_THREAD_PRIO,
            CPC_APP_THREAD_PREEMPTION_THRESHOLD,
            CPC_APP_THREAD_TIME_SLICE,
            CPC_APP_THREAD_DONT_START
        ) != TX_SUCCESS) {
      printf("CPC thread initializing error\n");
      return can_ip_status_e::CAN_IP_ERROR;
    }
  }

  if (tx_queue_create(
          &rx_packet_queue,
          (CHAR *)"CPC rx packet Queue",
          RX_FRAME_POOL_COUNT,
          rx_queue_memory,
          sizeof(rx_queue_memory)
      ) != TX_SUCCESS) {
    return can_ip_status_e::CAN_IP_ERROR;
  }

  if (tx_thread_resume(&cpc_Thread) != TX_SUCCESS) {
    return can_ip_status_e::CAN_IP_ERROR;
  }

  return can_ip_status_e::CAN_IP_SUCCESS;
}

/**
 * @brief
 *
 * @return can_IPv4_t
 */
can_IPv4_t ip_client::get_my_ip() {
  can_IPv4_t ip = {IPv4_DEFAULT_IP};

  while (1) {
    if (device_ip_addr_ip3 != 0) {
      break;
    }
  };

  ip.ip3 = device_ip_addr_ip3;

  return ip;
}

/**
 * @brief
 *
 * @param my_info
 * @return can_ip_status_e
 */
can_ip_status_e ip_client::announce_my_info(node_descriptor_t my_info) {}

/**
 * @brief
 *
 * @param ip
 * @param port
 * @return can_ip_status_e
 */
can_ip_status_e ip_client::create_UDP_socket(can_IPv4_t ip, uint32_t port) {
  can_ip_status_e status = can_ip_status_e::CAN_IP_SUCCESS;

  return status;
}

/**
 * @brief
 *
 * @param ip
 * @param port
 * @return can_ip_status_e
 */
can_ip_status_e ip_client::create_TCP_socket(can_IPv4_t ip, uint32_t port) {
  can_ip_status_e status = can_ip_status_e::CAN_IP_SUCCESS;

  return status;
}

/**
 * @brief
 *
 * @param data
 * @param len
 * @return can_ip_status_e
 */
can_ip_status_e ip_client::write_data(const uint8_t *data, uint8_t len) {
  can_ip_status_e status = can_ip_status_e::CAN_IP_SUCCESS;

  return status;
}

/**
 * @brief
 *
 * @param ip
 * @param port
 * @return can_ip_status_e
 */
can_ip_status_e ip_client::send_socket(can_IPv4_t ip, uint32_t port) {
  can_ip_status_e status = can_ip_status_e::CAN_IP_SUCCESS;

  return status;
}

/**
 * @brief
 *
 * @return can_ip_status_e
 */
can_ip_status_e ip_client::receive_socket() {
  can_ip_status_e status = can_ip_status_e::CAN_IP_SUCCESS;

  return status;
}

/**
 * @brief
 *
 * @param len
 * @return uint32_t
 */
uint32_t dlc_table(uint8_t len) {
#ifdef FDCAN1
  if (len <= 8)
    return len;

  if (len <= 12)
    return CAN_IP_DLC_BYTES_12;

  if (len <= 16)
    return CAN_IP_DLC_BYTES_16;

  if (len <= 20)
    return CAN_IP_DLC_BYTES_20;

  if (len <= 24)
    return CAN_IP_DLC_BYTES_24;

  if (len <= 32)
    return CAN_IP_DLC_BYTES_32;

  if (len <= 48)
    return CAN_IP_DLC_BYTES_48;

  return CAN_IP_DLC_BYTES_64;

#else
  if (len <= 8) {
    return len;
  } else {
    return CAN_IP_DLC_BYTES_8;
  }

#endif
}

/**
 * @brief
 *
 * @param can_ip_bus
 * @param RxFifoITs
 * @param RxLocation
 */
void rxfifo_callback(CAN_IP_HandleType *can_ip_bus, uint32_t RxFifoITs, uint32_t RxLocation) {
  static uint8_t rx_buffer[64]{};
  static CAN_IP_RxHeaderTypeDef rxheader{};

  if (can_ip_bus == can_ip::can_bus) {
    if (((RxFifoITs & CAN_IP_IT_RX_FIFO0_NEW_MESSAGE) != 0) ||
        ((RxFifoITs & CAN_IP_IT_RX_FIFO1_NEW_MESSAGE) != 0)) {
      HAL_FDCAN_GetRxMessage(can_ip::can_bus, RxLocation, &rxheader, rx_buffer);
      tx_queue_send(&can_ip::rx_packet_queue, rx_buffer, TX_NO_WAIT);
    }
  }
}

void client_TimeoutOccurredCallback(CAN_IP_HandleType *can_ip_bus) {
  if (can_ip_bus == can_ip::can_bus) {
    can_ip::timeout_flag = true;
  }
}

void client_RxFifo0Callback(CAN_IP_HandleType *can_ip_bus, uint32_t RxFifo0ITs) {
  can_ip::rxfifo_callback(can_ip_bus, RxFifo0ITs, CAN_IP_RX_FIFO0);
}

void client_RxFifo1Callback(CAN_IP_HandleType *can_ip_bus, uint32_t RxFifo1ITs) {
  can_ip::rxfifo_callback(can_ip_bus, RxFifo1ITs, CAN_IP_RX_FIFO1);
}
} // namespace can_ip
