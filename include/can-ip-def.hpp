/**
 * @file can-ip-def.hpp
 * @author your name (you@domain.com)
 * @brief
 * @version 0.1
 * @date 2026-12-09
 *
 * @copyright Copyright (c) 2026
 *
 */

#pragma once

#include "main.h"
#include <cstdint>

#define IPv4_ADDR(ip0, ip1, ip2, ip3) ((ip0 << 24) | (ip1 << 16) | (ip2 << 8) | (ip3))

#ifdef FDCAN1
#define CAN_IP_HandleType    FDCAN_HandleTypeDef
#define CAN_IP_FilterTypeDef FDCAN_FilterTypeDef
#define CAN_IP_ConfigFilter  HAL_FDCAN_ConfigFilter

#define CAN_IP_FILTER_MASK          FDCAN_FILTER_MASK
#define CAN_IP_FRAME_CLASSIC        FDCAN_FRAME_CLASSIC
#define CAN_IP_STANDARD_ID          FDCAN_STANDARD_ID
#define CAN_IP_FRAME_FD_BRS         FDCAN_FRAME_FD_BRS
#define CAN_IP_FRAME_FD_NO_BRS      FDCAN_FRAME_FD_NO_BRS
#define CAN_IP_EXTENDED_ID          FDCAN_EXTENDED_ID
#define CAN_IP_FILTER_TO_RXFIFO0_HP FDCAN_FILTER_TO_RXFIFO0_HP
#define CAN_IP_FILTER_TO_RXFIFO1_HP FDCAN_FILTER_TO_RXFIFO1_HP
#define CAN_IP_FILTER_TO_RXFIFO0    FDCAN_FILTER_TO_RXFIFO0
#define CAN_IP_FILTER_TO_RXFIFO1    FDCAN_FILTER_TO_RXFIFO1

#else
#define CAN_IP_HandleType    CAN_HandleTypeDef
#define CAN_IP_FilterTypeDef CAN_FilterTypeDef
#define CAN_IP_ConfigFilter  HAL_CAN_ConfigFilter

#define CAN_IP_FILTER_MASK CAN_FILTER_MASK
#endif

#define CAN_IP_CC_CAN 0x00
#define CAN_IP_FD_CAN 0x01

#define CAN_IP_MAX_BUS 3

namespace can_ip {
enum can_ip_status_e : uint8_t {
  CAN_IP_SUCCESS,
  CAN_IP_ERROR,
};

enum can_fifo_e : uint8_t {
  fifo0,
  fifo1,
};

struct can_IPv4 {
  uint8_t ip0;
  uint8_t ip1;
  uint8_t ip2;
  uint8_t ip3;
};

struct can_UDP {
  can_IPv4 Recipient_ip;
  uint16_t Recipient_port;
};

struct can_TCP {
  can_IPv4 Recipient_ip;
  uint16_t Recipient_port;
  can_IPv4 My_ip;
  uint16_t My_port;
};

}; // namespace can_ip
