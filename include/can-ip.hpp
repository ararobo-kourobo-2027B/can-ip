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
#define CAN_IP_HandleType FDCAN_HandleTypeDef
#else
#define CAN_IP_HandleType CAN_HandleTypeDef
#endif

namespace can_ip {
extern CAN_IP_HandleType *can_ip_bus[3];

can_ip_status_e can_ip_init();
can_ip_status_e can_ip_add_bus(CAN_IP_HandleType *can_bus);

void can_ip_stm32_fdcan_driver();

}; // namespace can_ip
