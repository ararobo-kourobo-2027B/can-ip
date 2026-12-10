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
  NX_IP nx_ip;
  NX_PACKET *packet;
  NX_PACKET_POOL packet_pool;
  UCHAR packet_mem_pool[PACKET_MEM_POOL_SIZE];
  UCHAR ip_stack_mem_pool[IP_STACK_MEM_POOL_SIZE];
  UCHAR arp_cache[ARP_CACHE_MEM_POOL_SIZE];
  bool udp_has_enable;
  bool tcp_has_enable;
  NX_UDP_SOCKET udp_socket;
  NX_TCP_SOCKET tcp_socket;

  public:
  can_ip_status init(const char *packet_name);

  public:
  can_ip_status set_my_ip();
  can_ip_status set_my_static_ip(can_IPv4 ip, const char *ip_thread_name);

  public:
  can_ip_status create_UDP_socket(const char *udp_socket_name, uint32_t port);
  can_ip_status create_TCP_socket(const char *tcp_socket_name);

  can_ip_status delete_UDP_socket();
  can_ip_status delete_TCP_socket();

  public:
  can_ip_status write_data(uint8_t *data, uint8_t len);
  can_ip_status send_socket(can_IPv4 ip, uint32_t port);
  can_ip_status receive_socket();
};

} // namespace can_ip
