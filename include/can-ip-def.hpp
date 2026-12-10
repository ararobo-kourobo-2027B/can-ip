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

#include <cstdint>

#define IPv4_ADDR(ip0, ip1, ip2, ip3) ((ip0 << 24) | (ip1 << 16) | (ip2 << 8) | (ip3))
#define IS_SUPPORT

namespace can_ip {
enum can_ip_status_e : uint8_t {
  CAN_IP_SUCCESS,
  CAN_IP_ERROR,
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
