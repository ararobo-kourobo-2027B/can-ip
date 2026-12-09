/**
 * @file can-ip-client.cpp
 * @author your name (you@domain.com)
 * @brief
 * @version 0.1
 * @date 2026-12-09
 *
 * @copyright Copyright (c) 2026
 *
 */

#include "include/can-ip-client.hpp"
#include "include/can-ip.hpp"
#include "nx_api.h"

namespace can_ip {

can_ip_status ip_client::set_ip() {}

can_ip_status ip_client::set_static_ip(can_IPv4 ip, char *ip_thread_name) {
  nx_ip_create(
      &nx_ip,
      ip_thread_name,
      IP_ADDRESS(ip.ip0, ip.ip1, ip.ip2, ip.ip3),
      IPv4_SUBNETMASK,
      &nx_packet_pool,
      &can_ip_stm32_fdcan_driver,
      &ip_stack,
      IP_STACK_SIZE,
      1
  );
}

}; // namespace can_ip