/**
 * @file can-ip-client.hpp
 * @author your name (you@domain.com)
 * @brief
 * @version 0.1
 * @date 2026-12-09
 *
 * @copyright Copyright (c) 2026
 *
 */

#pragma once

#include "can-ip-client-config.hpp"
#include "can-ip-config.hpp"
#include "can-ip-def.hpp"

#include "nx_api.h"

namespace can_ip {
class ip_client {
  protected:
  NX_IP nx_ip;
  NX_PACKET_POOL nx_packet_pool;
  UCHAR ip_stack[IP_STACK_SIZE];

  public:
  can_ip_status set_ip();
  can_ip_status set_static_ip(can_IPv4 ip, char *ip_thread_name);
};

} // namespace can_ip
