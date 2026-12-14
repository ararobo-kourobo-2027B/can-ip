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
#include "fdcan.h"
#include "nx_api.h"

#ifdef FDCAN1
#define CAN_IP_HandleType    FDCAN_HandleTypeDef
#define CAN_IP_FilterTypeDef FDCAN_FilterTypeDef
#else
#define CAN_IP_HandleType    CAN_HandleTypeDef
#define CAN_IP_FilterTypeDef CAN_FilterTypeDef
#endif

namespace can_ip {
extern CAN_IP_HandleType *can_ip_bus[3];
extern can_fifo_e can_fifo[3];

can_ip_status_e init();
can_ip_status_e add_bus(CAN_IP_HandleType *can_bus, can_fifo_e fifo);

can_ip_status_e
setting_stop_transmit_id(CAN_IP_FilterTypeDef *filter, uint8_t frame_type, can_fifo_e can_fifo);
can_ip_status_e
setting_init_packet_id(CAN_IP_FilterTypeDef *filter, uint8_t frame_type, can_fifo_e can_fifo);

}; // namespace can_ip
