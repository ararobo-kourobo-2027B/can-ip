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
#include "nx_api.h"

namespace can_ip {
can_ip_status can_ip_init();

VOID can_ip_stm32_fdcan_driver(NX_IP_DRIVER *ip_driver);

}; // namespace can_ip
