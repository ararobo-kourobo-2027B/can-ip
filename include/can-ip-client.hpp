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
  CAN_IP_HandleType *can_bus = nullptr;
  uint32_t frame_id{};
  uint8_t frame_data[64]{};
  uint8_t frame_size{};
  bool request_frame{};

  protected:
  can_ip_status_e send();
  can_ip_status_e wait_receive();
  uint16_t dlc_table(uint8_t len);

  public:
  can_ip_status_e init();
  void set_my_bus(CAN_IP_HandleType *present_can_bus);

  public:
  can_IPv4 get_my_ip();

  public:
  can_ip_status_e create_UDP_socket(can_IPv4 ip, uint32_t port);
  can_ip_status_e create_TCP_socket(can_IPv4 ip, uint32_t port);

  // can_ip_status_e delete_UDP_socket();
  // can_ip_status_e delete_TCP_socket();

  public:
  can_ip_status_e write_data(uint8_t *data, uint8_t len);
  can_ip_status_e send_socket(can_IPv4 ip, uint32_t port);
  can_ip_status_e receive_socket();
};

} // namespace can_ip
