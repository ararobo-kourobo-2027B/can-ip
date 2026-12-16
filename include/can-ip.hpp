/**
 * @file can-ip.hpp
 * @author your name (you@domain.com)
 * @brief
 * @version 0.1
 * @date 2026-12-09
 *
 * @copyright Copyright (c) 2026
 *
 */

#pragma once

#include "can-ip-config.hpp"
#include "can-ip-def.hpp"
#include "main.h"
#include "tx_api.h"

#ifdef FDCAN1
#include "fdcan.h"
#else
#include "can.h"
#endif

namespace can_ip {
extern CAN_IP_HandleType *can_ip_bus[CAN_IP_MAX_BUS];
extern can_fifo_e can_fifo[CAN_IP_MAX_BUS];
extern TX_SEMAPHORE bus_timeout_sem[3];

can_ip_status_e init();
can_ip_status_e add_bus(CAN_IP_HandleType *can_bus, can_fifo_e fifo);
CAN_IP_HandleType *present_bus(uint8_t count_nummber);

__weak void client_TimeoutOccurredCallback(FDCAN_HandleTypeDef *hfdcan) {};
__weak void client_TxEventFifoCallback(FDCAN_HandleTypeDef *hfdcan, uint32_t TxEventFifoITs) {};
__weak void client_RxFifo0Callback(FDCAN_HandleTypeDef *hfdcan, uint32_t RxFifo0ITs) {};
__weak void client_RxFifo1Callback(FDCAN_HandleTypeDef *hfdcan, uint32_t RxFifo1ITs) {};
__weak void client_TxBufferCompleteCallback(FDCAN_HandleTypeDef *hfdcan, uint32_t BufferIndexes) {};
__weak void client_TxBufferAbortCallback(FDCAN_HandleTypeDef *hfdcan, uint32_t BufferIndexes) {};
__weak void client_HighPriorityMessageCallback(FDCAN_HandleTypeDef *hfdcan) {};

__weak void server_TimeoutOccurredCallback(FDCAN_HandleTypeDef *hfdcan) {};
__weak void server_TxEventFifoCallback(FDCAN_HandleTypeDef *hfdcan, uint32_t TxEventFifoITs) {};
__weak void server_RxFifo0Callback(FDCAN_HandleTypeDef *hfdcan, uint32_t RxFifo0ITs) {};
__weak void server_RxFifo1Callback(FDCAN_HandleTypeDef *hfdcan, uint32_t RxFifo1ITs) {};
__weak void server_TxBufferCompleteCallback(FDCAN_HandleTypeDef *hfdcan, uint32_t BufferIndexes) {};
__weak void server_TxBufferAbortCallback(FDCAN_HandleTypeDef *hfdcan, uint32_t BufferIndexes) {};
__weak void server_HighPriorityMessageCallback(FDCAN_HandleTypeDef *hfdcan) {};

}; // namespace can_ip
