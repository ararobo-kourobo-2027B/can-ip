/**
 * @file can-ip-client-config.hpp
 * @author your name (you@domain.com)
 * @brief
 * @version 0.1
 * @date 2026-12-09
 *
 * @copyright Copyright (c) 2026
 *
 */

#pragma once

#include "stm32g4xx.h"
#include <cstdint>

namespace can_ip {

constexpr uint32_t CAN_IP_CLIENT_DEFAULT_PORT = 50000;
constexpr uint32_t CPC_APP_MEM_POOL_SIZE      = 4096;
// can ip client

} // namespace can_ip
