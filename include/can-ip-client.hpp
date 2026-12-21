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

/* ip clientは一つのインスタンスを持つことを前提につくっており、
   複数のインスタンスを作った場合このクラスは壊れる。 */
namespace can_ip {
class ip_client {
  private:
  __ALIGN_BEGIN UCHAR cpc_byte_pool_buffer[CPC_APP_MEM_POOL_SIZE] __ALIGN_END;
  TX_BYTE_POOL cpc_app_byte_pool;
  TX_THREAD can_ip_Thread;

  public:
  can_ip_status_e init(CAN_IP_HandleType *can_ip_bus);

  public:
  can_IPv4_t get_my_ip();

  public:
  can_ip_status_e create_UDP_socket(can_IPv4_t ip, uint32_t port);
  can_ip_status_e create_TCP_socket(can_IPv4_t ip, uint32_t port);

  // can_ip_status_e delete_UDP_socket();
  // can_ip_status_e delete_TCP_socket();

  public:
  can_ip_status_e write_data(const uint8_t *data, uint8_t len);
  can_ip_status_e send_socket(can_IPv4_t ip, uint32_t port);
  can_ip_status_e receive_socket();
};

} // namespace can_ip
