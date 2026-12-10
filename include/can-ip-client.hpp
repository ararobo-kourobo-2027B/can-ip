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
#include "can-ip.hpp"

#include "nx_api.h"

namespace can_ip {
class ip_client {
  protected:
  public:
  can_ip_status_e init();

  public:
  can_ip_status_e set_my_ip(can_IPv4 *ip);
  can_ip_status_e set_my_static_ip(can_IPv4 ip);

  public:
  can_ip_status_e create_UDP_socket(can_IPv4 ip, uint32_t port);
  can_ip_status_e create_TCP_socket(can_IPv4 ip, uint32_t port);

  can_ip_status_e delete_UDP_socket();
  can_ip_status_e delete_TCP_socket();

  public:
  can_ip_status_e write_data(uint8_t *data, uint8_t len);
  can_ip_status_e send_socket(can_IPv4 ip, uint32_t port);
  can_ip_status_e receive_socket();
};

} // namespace can_ip
