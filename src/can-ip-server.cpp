/**
 * @file can-ip-server.cpp
 * @author your name (you@domain.com)
 * @brief
 * @version 0.1
 * @date 2026-12-09
 *
 * @copyright Copyright (c) 2026
 *
 */

#include "can-ip-server.hpp"

#include "nx_packet.h"
#include "tx_api.h"

#include "can-ip.hpp"

#include <cstdio>

namespace can_ip {

static constexpr uint32_t CPS_APP_MEM_POOL_SIZE = 8192;
static __ALIGN_BEGIN UCHAR cps_byte_pool_buffer[CPS_APP_MEM_POOL_SIZE] __ALIGN_END;
static TX_BYTE_POOL cps_app_byte_pool{};
static TX_THREAD cps_Thread{};

static CAN_IP_HandleType *can_bus[CAN_IP_MAX_BUS]{};
static uint8_t bus_counter{};

static TX_QUEUE rx_packet_queue[CAN_IP_MAX_BUS]{};
static constexpr uint32_t RX_FRAME_POOL_COUNT = TX_16_ULONG;
static ULONG rx_queue_memory[CAN_IP_MAX_BUS][RX_FRAME_POOL_COUNT]{};

static TX_QUEUE rx_header_queue[CAN_IP_MAX_BUS]{};
static constexpr uint32_t RX_HEADER_QUEUE_MSG_WORDS = TX_2_ULONG;
static ULONG rx_header_queue_memory[CAN_IP_MAX_BUS][RX_HEADER_QUEUE_MSG_WORDS]{};

static constexpr uint32_t CPS_APP_STACK_SIZE                  = 4096;
static constexpr uint32_t CPS_APP_THREAD_PRIO                 = 9;
static constexpr uint32_t CPS_APP_THREAD_PREEMPTION_THRESHOLD = CPS_APP_THREAD_PRIO;
static constexpr uint32_t CPS_APP_THREAD_TIME_SLICE           = TX_NO_TIME_SLICE;
static constexpr uint32_t CPS_APP_THREAD_AUTO_START           = TX_AUTO_START;
static constexpr uint32_t CPS_APP_THREAD_DONT_START           = TX_DONT_START;

static can_ip_status_e send(uint8_t bus_num, uint8_t *data, uint8_t len, uint32_t id);
static uint32_t wait_receive(uint8_t *bus_num, uint8_t *data, uint32_t *id, uint16_t timeout);
static uint32_t dlc_table(uint8_t len);
static VOID cps_main_thread(ULONG thread_input);
static void rxfifo_callback(CAN_IP_HandleType *can_ip_bus, uint32_t RxFifoITs, uint32_t RxLocation);

VOID cps_main_thread(ULONG thread_input) {
  while (1) {
  };
}

can_ip_status_e ip_server::add_bus(CAN_IP_HandleType *can_ip_bus) {

  if (can_ip_bus == nullptr) {
    return can_ip_status_e::CAN_IP_ERROR;
  }
  if (bus_counter >= CAN_IP_MAX_BUS) {
    return can_ip_status_e::CAN_IP_ERROR;
  }

  can_bus[bus_counter] = can_ip_bus;
  bus_counter++;

  return can_ip_status_e::CAN_IP_SUCCESS;
}

can_ip_status_e ip_server::init() {
  CHAR *pointer;

  if (tx_byte_pool_create(
          &cps_app_byte_pool,
          (CHAR *)"CPS App memory pool",
          cps_byte_pool_buffer,
          CPS_APP_MEM_POOL_SIZE
      ) != TX_SUCCESS) {
    return can_ip_status_e::CAN_IP_ERROR;
  } else {

    if (tx_byte_allocate(&cps_app_byte_pool, (VOID **)&pointer, CPS_APP_STACK_SIZE, TX_NO_WAIT) !=
        TX_SUCCESS) {
      printf("CPS pool allocate error\n");
      return can_ip_status_e::CAN_IP_ERROR;
    }

    if (tx_thread_create(
            &cps_Thread,
            (CHAR *)"CPS Thread",
            cps_main_thread,
            0,
            pointer,
            CPS_APP_STACK_SIZE,
            CPS_APP_THREAD_PRIO,
            CPS_APP_THREAD_PREEMPTION_THRESHOLD,
            CPS_APP_THREAD_TIME_SLICE,
            CPS_APP_THREAD_DONT_START
        ) != TX_SUCCESS) {
      printf("CPS thread initializing error\n");
      return can_ip_status_e::CAN_IP_ERROR;
    }
  }

  for (uint8_t i = 0; i < bus_counter; i++) {
    if (tx_queue_create(
            &rx_packet_queue[i],
            (CHAR *)"CPS rx packet Queue",
            RX_FRAME_POOL_COUNT,
            rx_queue_memory[i],
            sizeof(rx_queue_memory[i])
        ) != TX_SUCCESS) {
      return can_ip_status_e::CAN_IP_ERROR;
    }
    if (tx_queue_create(
            &rx_header_queue[i],
            (CHAR *)"CPS header Queue",
            RX_HEADER_QUEUE_MSG_WORDS,
            rx_header_queue_memory[i],
            sizeof(rx_header_queue_memory[i])
        ) != TX_SUCCESS) {
      return can_ip_status_e::CAN_IP_ERROR;
    }
  }

  if (tx_thread_resume(&cps_Thread) != TX_SUCCESS) {
    return can_ip_status_e::CAN_IP_ERROR;
  }

  return can_ip_status_e::CAN_IP_SUCCESS;
}

void rxfifo_callback(CAN_IP_HandleType *can_ip_bus, uint32_t RxFifoITs, uint32_t RxLocation) {
  static uint8_t rx_buffer[64]{};
  static CAN_IP_RxHeaderTypeDef rxheader{};
  static ULONG header[can_ip::RX_HEADER_QUEUE_MSG_WORDS]{};

  for (uint8_t i = 0; i < bus_counter; i++) {
    if (can_ip_bus == can_ip::can_bus[i]) {
      if (((RxFifoITs & CAN_IP_IT_RX_FIFO0_NEW_MESSAGE) != 0) ||
          ((RxFifoITs & CAN_IP_IT_RX_FIFO1_NEW_MESSAGE) != 0)) {
        HAL_FDCAN_GetRxMessage(can_ip::can_bus[i], RxLocation, &rxheader, rx_buffer);
        tx_queue_send(&can_ip::rx_packet_queue[i], rx_buffer, TX_NO_WAIT);
        header[0] = rxheader.DataLength;
        header[1] = rxheader.Identifier;
        tx_queue_send(&can_ip::rx_header_queue[i], &header, TX_NO_WAIT);
      }
    }
  }
}

void server_TimeoutOccurredCallback(CAN_IP_HandleType *can_ip_bus) {}

void server_RxFifo0Callback(CAN_IP_HandleType *can_ip_bus, uint32_t RxFifo0ITs) {
  can_ip::rxfifo_callback(can_ip_bus, RxFifo0ITs, CAN_IP_RX_FIFO0);
}

void server_RxFifo1Callback(CAN_IP_HandleType *can_ip_bus, uint32_t RxFifo1ITs) {
  can_ip::rxfifo_callback(can_ip_bus, RxFifo1ITs, CAN_IP_RX_FIFO1);
}
} // namespace can_ip
