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
#include "nx_api.h"
#include "nx_packet.h"

#include <cstdio>

namespace can_ip {
static TX_SEMAPHORE main_thread_sem;
static TX_SEMAPHORE stop_transmit_sem;
static TX_SEMAPHORE init_packet_sem;
static TX_SEMAPHORE default_packet_sem;

static CAN_IP_HandleType *can_bus = nullptr;
static uint32_t frame_id{};
static uint8_t frame_data[PAYLOAD_SIZE]{};
static uint8_t frame_size{};
static bool request_frame{};

static can_ip_status_e send();
static can_ip_status_e wait_receive(uint16_t timeout);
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

can_ip_status_e send() {
  CAN_IP_TxHeaderTypeDef txheader;

  if (can_bus == nullptr) {
    return CAN_IP_ERROR;
  }

  if (CAN_IP_GetTxFifoFreeLevel(can_bus) == 0) {
    return CAN_IP_ERROR;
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
    return CAN_IP_ERROR;
  }
  if (request_frame) {
    txheader.TxFrameType = CAN_IP_REMOTE_FRAME;
  } else {
    txheader.TxFrameType = CAN_IP_DATA_FRAME;
  }
  txheader.DataLength          = dlc_table(frame_size);
  txheader.ErrorStateIndicator = CAN_IP_ESI_ACTIVE;
  txheader.TxEventFifoControl  = CAN_IP_STORE_TX_EVENTS;
  txheader.MessageMarker       = 0;

  if (CAN_IP_AddMessageToTxFifoQ(can_bus, &txheader, frame_data) != HAL_OK) {
    return CAN_IP_ERROR;
  }

  return CAN_IP_SUCCESS;
}

can_ip_status_e wait_receive(uint16_t timeout) {
  can_ip_status_e status = CAN_IP_SUCCESS;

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

can_ip_status_e ip_client::init() {
  CHAR *pointer;

  if (tx_byte_pool_create(
          &cpc_app_byte_pool,
          (CHAR *)"CPC App memory pool",
          cpc_byte_pool_buffer,
          CPC_APP_MEM_POOL_SIZE
      ) != TX_SUCCESS) {
    return CAN_IP_ERROR;
  } else {

    if (tx_byte_allocate(&cpc_app_byte_pool, (VOID **)&pointer, CPC_APP_STACK_SIZE, TX_NO_WAIT) !=
        TX_SUCCESS) {
      printf("CPC pool allocate error\n");
      return CAN_IP_ERROR;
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
      return CAN_IP_ERROR;
    }
  }

  if (tx_semaphore_create(&main_thread_sem, (CHAR *)"cpc main therad semafo", 0) != TX_SUCCESS) {
    return CAN_IP_ERROR;
  }

  return CAN_IP_SUCCESS;
}

void ip_client::set_my_bus(CAN_IP_HandleType *present_can_bus) {
  can_bus = present_can_bus;
}

can_IPv4 ip_client::get_my_ip() {
  can_IPv4 ip = {IPv4_DEFAULT_IP};

  return ip;
}

can_ip_status_e ip_client::create_UDP_socket(can_IPv4 ip, uint32_t port) {
  can_ip_status_e status = CAN_IP_SUCCESS;

  return status;
}

can_ip_status_e ip_client::create_TCP_socket(can_IPv4 ip, uint32_t port) {
  can_ip_status_e status = CAN_IP_SUCCESS;

  return status;
}

can_ip_status_e ip_client::write_data(uint8_t *data, uint8_t len) {
  can_ip_status_e status = CAN_IP_SUCCESS;

  return status;
}

can_ip_status_e ip_client::send_socket(can_IPv4 ip, uint32_t port) {
  can_ip_status_e status = CAN_IP_SUCCESS;

  return status;
}

can_ip_status_e ip_client::receive_socket() {
  can_ip_status_e status = CAN_IP_SUCCESS;

  return status;
}

void client_TimeoutOccurredCallback(FDCAN_HandleTypeDef *hfdcan) {
  if (hfdcan == can_bus) {
  }
};

void client_TxEventFifoCallback(FDCAN_HandleTypeDef *hfdcan, uint32_t TxEventFifoITs) {};

void client_RxFifo0Callback(FDCAN_HandleTypeDef *hfdcan, uint32_t RxFifo0ITs) {

};

void client_RxFifo1Callback(FDCAN_HandleTypeDef *hfdcan, uint32_t RxFifo1ITs) {};

void client_TxBufferCompleteCallback(FDCAN_HandleTypeDef *hfdcan, uint32_t BufferIndexes) {};

void client_TxBufferAbortCallback(FDCAN_HandleTypeDef *hfdcan, uint32_t BufferIndexes) {};

void client_HighPriorityMessageCallback(FDCAN_HandleTypeDef *hfdcan) {};

}; // namespace can_ip
