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

#include "can-ip-client.hpp"
#include "nx_api.h"
#include "nx_packet.h"

namespace can_ip {

can_ip_status_e ip_client::init() {
  can_ip_status_e status = CAN_IP_SUCCESS;

  return status;
}

can_ip_status_e ip_client::set_my_ip(can_IPv4 *ip) {
  can_ip_status_e status = CAN_IP_SUCCESS;

  return status;
}

can_ip_status_e ip_client::set_my_static_ip(can_IPv4 ip) {
  can_ip_status_e status = CAN_IP_SUCCESS;

  return status;
}

can_ip_status_e ip_client::create_UDP_socket(can_IPv4 ip, uint32_t port) {
  can_ip_status_e status = CAN_IP_SUCCESS;

  return status;
}

can_ip_status_e ip_client::create_TCP_socket(can_IPv4 ip, uint32_t port) {
  can_ip_status_e status = CAN_IP_SUCCESS;

  return status;
}

can_ip_status_e ip_client::write_data(uint8_t *data, uint8_t len) {
  can_ip_status_e status = CAN_IP_SUCCESS;

  return status;
}

can_ip_status_e ip_client::send_socket(can_IPv4 ip, uint32_t port) {
  can_ip_status_e status = CAN_IP_SUCCESS;

  return status;
}

can_ip_status_e ip_client::receive_socket() {
  can_ip_status_e status = CAN_IP_SUCCESS;

  return status;
}

}; // namespace can_ip