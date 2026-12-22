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
static constexpr uint32_t RX_PACKET_QUEUE_MSG_WORDS = TX_16_ULONG;
static ULONG rx_queue_memory[CAN_IP_MAX_BUS][RX_PACKET_QUEUE_MSG_WORDS]{};

static constexpr uint32_t CPS_APP_STACK_SIZE                  = 4096;
static constexpr uint32_t CPS_APP_THREAD_PRIO                 = 9;
static constexpr uint32_t CPS_APP_THREAD_PREEMPTION_THRESHOLD = CPS_APP_THREAD_PRIO;
static constexpr uint32_t CPS_APP_THREAD_TIME_SLICE           = TX_NO_TIME_SLICE;
static constexpr uint32_t CPS_APP_THREAD_AUTO_START           = TX_AUTO_START;

static VOID cps_main_thread(ULONG thread_input);

VOID cps_main_thread(ULONG thread_input) {}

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
            CPS_APP_THREAD_AUTO_START
        ) != TX_SUCCESS) {
      printf("CPS thread initializing error\n");
      return can_ip_status_e::CAN_IP_ERROR;
    }
  }

  for (uint8_t i = 0; i < bus_counter; i++) {
    if (tx_queue_create(
            &rx_packet_queue[i],
            (CHAR *)"CPS rx packet Queue",
            RX_PACKET_QUEUE_MSG_WORDS,
            rx_queue_memory[i],
            sizeof(rx_packet_queue[i])
        ) != TX_SUCCESS) {
      return can_ip_status_e::CAN_IP_ERROR;
    }
  }

  return can_ip_status_e::CAN_IP_SUCCESS;
}

} // namespace can_ip

extern "C" {
void server_TimeoutOccurredCallback(CAN_IP_HandleType *can_ip_bus) {}

void server_RxFifo0Callback(CAN_IP_HandleType *can_ip_bus, uint32_t RxFifo0ITs) {}

void server_RxFifo1Callback(CAN_IP_HandleType *can_ip_bus, uint32_t RxFifo1ITs) {}
}
