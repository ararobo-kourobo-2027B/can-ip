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

can_ip_status_e init();
can_ip_status_e add_bus(CAN_IP_HandleType *can_bus, can_fifo_e fifo);
CAN_IP_HandleType *present_bus(uint8_t count_nummber);

void client_TimeoutOccurredCallback(CAN_IP_HandleType *hfdcan);
void client_TxEventFifoCallback(CAN_IP_HandleType *hfdcan, uint32_t TxEventFifoITs);
void client_RxFifo0Callback(CAN_IP_HandleType *hfdcan, uint32_t RxFifo0ITs);
void client_RxFifo1Callback(CAN_IP_HandleType *hfdcan, uint32_t RxFifo1ITs);
void client_TxBufferCompleteCallback(CAN_IP_HandleType *hfdcan, uint32_t BufferIndexes);
void client_TxBufferAbortCallback(CAN_IP_HandleType *hfdcan, uint32_t BufferIndexes);
void client_HighPriorityMessageCallback(CAN_IP_HandleType *hfdcan);

void server_TimeoutOccurredCallback(CAN_IP_HandleType *hfdcan);
void server_TxEventFifoCallback(CAN_IP_HandleType *hfdcan, uint32_t TxEventFifoITs);
void server_RxFifo0Callback(CAN_IP_HandleType *hfdcan, uint32_t RxFifo0ITs);
void server_RxFifo1Callback(CAN_IP_HandleType *hfdcan, uint32_t RxFifo1ITs);
void server_TxBufferCompleteCallback(CAN_IP_HandleType *hfdcan, uint32_t BufferIndexes);
void server_TxBufferAbortCallback(CAN_IP_HandleType *hfdcan, uint32_t BufferIndexes);
void server_HighPriorityMessageCallback(CAN_IP_HandleType *hfdcan);

}; // namespace can_ip
