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

namespace can_ip {
constexpr uint32_t IPv4_ADDR(uint8_t ip0, uint8_t ip1, uint8_t ip2, uint8_t ip3) {
  return (static_cast<uint32_t>(ip0) << 24) | (static_cast<uint32_t>(ip1) << 16) |
         (static_cast<uint32_t>(ip2) << 8) | static_cast<uint32_t>(ip3);
}
} // namespace can_ip

#ifdef FDCAN1
using CAN_IP_HandleType         = FDCAN_HandleTypeDef;
using CAN_IP_FilterTypeDef      = FDCAN_FilterTypeDef;
using CAN_IP_TxHeaderTypeDef    = FDCAN_TxHeaderTypeDef;
using CAN_IP_RxHeaderTypeDef    = FDCAN_RxHeaderTypeDef;
using CAN_IP_TxEventFifoTypeDef = FDCAN_TxEventFifoTypeDef;

#define CAN_IP_ConfigFilter           HAL_FDCAN_ConfigFilter
#define CAN_IP_ResetTimestampCounter  HAL_FDCAN_ResetTimestampCounter
#define CAN_IP_ConfigGlobalFilter     HAL_FDCAN_ConfigGlobalFilter
#define CAN_IP_ConfigRxFifoOverwrite  HAL_FDCAN_ConfigRxFifoOverwrite
#define CAN_IP_ConfigTimeoutCounter   HAL_FDCAN_ConfigTimeoutCounter
#define CAN_IP_EnableTimeoutCounter   HAL_FDCAN_EnableTimeoutCounter
#define CAN_IP_ConfigTimestampCounter HAL_FDCAN_ConfigTimestampCounter
#define CAN_IP_EnableTimestampCounter HAL_FDCAN_EnableTimestampCounter
#define CAN_IP_Start                  HAL_FDCAN_Start
#define CAN_IP_ActivateNotification   HAL_FDCAN_ActivateNotification
#define CAN_IP_GetTxFifoFreeLevel     HAL_FDCAN_GetTxFifoFreeLevel
#define CAN_IP_AddMessageToTxFifoQ    HAL_FDCAN_AddMessageToTxFifoQ

constexpr uint32_t CAN_IP_FILTER_MASK              = FDCAN_FILTER_MASK;
constexpr uint32_t CAN_IP_FRAME_CLASSIC            = FDCAN_FRAME_CLASSIC;
constexpr uint32_t CAN_IP_STANDARD_ID              = FDCAN_STANDARD_ID;
constexpr uint32_t CAN_IP_FRAME_FD_BRS             = FDCAN_FRAME_FD_BRS;
constexpr uint32_t CAN_IP_FRAME_FD_NO_BRS          = FDCAN_FRAME_FD_NO_BRS;
constexpr uint32_t CAN_IP_EXTENDED_ID              = FDCAN_EXTENDED_ID;
constexpr uint32_t CAN_IP_FILTER_TO_RXFIFO0_HP     = FDCAN_FILTER_TO_RXFIFO0_HP;
constexpr uint32_t CAN_IP_FILTER_TO_RXFIFO1_HP     = FDCAN_FILTER_TO_RXFIFO1_HP;
constexpr uint32_t CAN_IP_FILTER_TO_RXFIFO0        = FDCAN_FILTER_TO_RXFIFO0;
constexpr uint32_t CAN_IP_FILTER_TO_RXFIFO1        = FDCAN_FILTER_TO_RXFIFO1;
constexpr uint32_t CAN_IP_CLASSIC_CAN              = FDCAN_CLASSIC_CAN;
constexpr uint32_t CAN_IP_FD_CAN                   = FDCAN_FD_CAN;
constexpr uint32_t CAN_IP_DATA_FRAME               = FDCAN_DATA_FRAME;
constexpr uint32_t CAN_IP_REMOTE_FRAME             = FDCAN_REMOTE_FRAME;
constexpr uint32_t CAN_IP_ESI_ACTIVE               = FDCAN_ESI_ACTIVE;
constexpr uint32_t CAN_IP_BRS_ON                   = FDCAN_BRS_ON;
constexpr uint32_t CAN_IP_BRS_OFF                  = FDCAN_BRS_OFF;
constexpr uint32_t CAN_IP_STORE_TX_EVENTS          = FDCAN_STORE_TX_EVENTS;
constexpr uint32_t CAN_IP_REJECT                   = FDCAN_REJECT;
constexpr uint32_t CAN_IP_REJECT_REMOTE            = FDCAN_REJECT_REMOTE;
constexpr uint32_t CAN_IP_RX_FIFO0                 = FDCAN_RX_FIFO0;
constexpr uint32_t CAN_IP_RX_FIFO1                 = FDCAN_RX_FIFO1;
constexpr uint32_t CAN_IP_RX_FIFO_OVERWRITE        = FDCAN_RX_FIFO_OVERWRITE;
constexpr uint32_t CAN_IP_TIMEOUT_RX_FIFO0         = FDCAN_TIMEOUT_RX_FIFO0;
constexpr uint32_t CAN_IP_TIMEOUT_RX_FIFO1         = FDCAN_TIMEOUT_RX_FIFO1;
constexpr uint32_t CAN_IP_TIMESTAMP_PRESC_1        = FDCAN_TIMESTAMP_PRESC_1;
constexpr uint32_t CAN_IP_TIMESTAMP_INTERNAL       = FDCAN_TIMESTAMP_INTERNAL;
constexpr uint32_t CAN_IP_IT_TIMEOUT_OCCURRED      = FDCAN_IT_TIMEOUT_OCCURRED;
constexpr uint32_t CAN_IP_IT_TIMESTAMP_WRAPAROUND  = FDCAN_IT_TIMESTAMP_WRAPAROUND;
constexpr uint32_t CAN_IP_IT_TX_EVT_FIFO_NEW_DATA  = FDCAN_IT_TX_EVT_FIFO_NEW_DATA;
constexpr uint32_t CAN_IP_IT_RX_FIFO0_NEW_MESSAGE  = FDCAN_IT_RX_FIFO0_NEW_MESSAGE;
constexpr uint32_t CAN_IP_IT_RX_FIFO1_NEW_MESSAGE  = FDCAN_IT_RX_FIFO1_NEW_MESSAGE;
constexpr uint32_t CAN_IP_IT_RX_FIFO0_MESSAGE_LOST = FDCAN_IT_RX_FIFO0_MESSAGE_LOST;
constexpr uint32_t CAN_IP_IT_RX_FIFO1_MESSAGE_LOST = FDCAN_IT_RX_FIFO1_MESSAGE_LOST;
constexpr uint32_t CAN_IP_DLC_BYTES_8              = FDCAN_DLC_BYTES_8;
constexpr uint32_t CAN_IP_DLC_BYTES_12             = FDCAN_DLC_BYTES_12;
constexpr uint32_t CAN_IP_DLC_BYTES_16             = FDCAN_DLC_BYTES_16;
constexpr uint32_t CAN_IP_DLC_BYTES_20             = FDCAN_DLC_BYTES_20;
constexpr uint32_t CAN_IP_DLC_BYTES_24             = FDCAN_DLC_BYTES_24;
constexpr uint32_t CAN_IP_DLC_BYTES_32             = FDCAN_DLC_BYTES_32;
constexpr uint32_t CAN_IP_DLC_BYTES_48             = FDCAN_DLC_BYTES_48;
constexpr uint32_t CAN_IP_DLC_BYTES_64             = FDCAN_DLC_BYTES_64;

#else
#define CAN_IP_HandleType         CAN_HandleTypeDef
#define CAN_IP_FilterTypeDef      CAN_FilterTypeDef
#define CAN_IP_TxHeaderTypeDef    CAN_TxHeaderTypeDef
#define CAN_IP_RxHeaderTypeDef    CAN_RxHeaderTypeDef
#define CAN_IP_TxEventFifoTypeDef CAN_TxEventFifoTypeDef

#define CAN_IP_ConfigFilter HAL_CAN_ConfigFilter

#define CAN_IP_FILTER_MASK CAN_FILTER_MASK
#endif

constexpr uint32_t CAN_IP_CC_CAN_MODE = 0x00;
constexpr uint32_t CAN_IP_FD_CAN_MODE = 0x01;

constexpr uint8_t CAN_IP_MAX_BUS = 3;

constexpr uint32_t CAN_IP_PROTOCOL_DEFAULT_FILTERINDEX = 0;

namespace can_ip {

// uint8_t TDC_OFFSET(const CAN_IP_HandleType *can_bus) {
//   return (uint8_t)(300.0f / (1000.0f / (float)(can_bus->Init.DataTimeSeg1 +
//                                                can_bus->Init.DataTimeSeg2 + 1.0f)));
// }

enum class can_ip_status_e : uint8_t {
  CAN_IP_SUCCESS,
  CAN_IP_ERROR,
};

enum class can_fifo_e : uint8_t {
  fifo0,
  fifo1,
};

struct check_ip_frame_t {
  uint8_t MAC[6];
  uint16_t state;
};

struct can_IPv4_t {
  uint8_t ip0;
  uint8_t ip1;
  uint8_t ip2;
  uint8_t ip3;
};

struct can_UDP_t {
  can_IPv4_t Recipient_ip;
  uint16_t Recipient_port;
};

struct can_TCP_t {
  can_IPv4_t Recipient_ip;
  uint16_t Recipient_port;
  can_IPv4_t My_ip;
  uint16_t My_port;
};

enum class cmd_e : uint8_t {
  MY_INFO,
};

// 「どこ」: 物理位置やサブシステム（プロジェクトに合わせて増やす）
enum class node_location_e : uint8_t {
  UNKNOWN = 0x00,
  CHASSIS = 0x01,
  ARM     = 0x02,
  HEAD    = 0x03,
};

enum class node_detail_e : uint8_t {
  UNKNOWN     = 0x00,
  FRONT       = 0x01,
  FRONT_LEFT  = 0x02,
  FRONT_RIGHT = 0x03,
  REAR_LEFT   = 0x04,
  REAR_RIGHT  = 0x05,
};

// 「どういう役割か」: 機能種別
enum class node_role_e : uint8_t {
  UNKNOWN     = 0x00,
  SERVER      = 0x01,
  MOTOR       = 0x02,
  SERVO       = 0x03,
  SENSOR_DIST = 0x04,
  SENSOR_IMU  = 0x05,
  ACTUATOR    = 0x06,
  USER_IO     = 0x07,
};

struct node_descriptor_t {
  node_location_e location;
  node_detail_e detail;
  node_role_e role;
  uint8_t instance_id;
};

} // namespace can_ip
