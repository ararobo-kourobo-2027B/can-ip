/**
 * @file can-ip-config.hpp
 * @author your name (you@domain.com)
 * @brief
 * @version 0.1
 * @date 2026-12-09
 *
 * @copyright Copyright (c) 2026
 *
 */

#pragma once

#include "can-ip-def.hpp"

#define STATIC_IPv4_MOTOR_1 192, 168, 1, 1
#define STATIC_IPv4_MOTOR_2 192, 168, 1, 2
#define STATIC_IPv4_MOTOR_3 192, 168, 1, 3
#define STATIC_IPv4_MOTOR_4 192, 168, 1, 4
#define STATIC_IPv4_SERVER  192, 168, 0, 0
#define STATIC_IPv4_WL      192, 168, 10, 0

#define IPv4_SUBNETMASK IPv4_ADDR(255, 255, 255, 00)

#define IP_STACK_SIZE 4096