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

can_ip_status ip_client::init(const char *packet_name) {
  can_ip_status status = CAN_IP_SUCCESS;

  if (nx_packet_pool_create(
          &packet_pool, (CHAR *)packet_name, PAYLOAD_SIZE, packet_mem_pool, sizeof(packet_mem_pool)
      ) != NX_SUCCESS) {
    status = CAN_IP_ERROR;
  }

  return status;
}

can_ip_status ip_client::set_my_ip() {
  can_ip_status status = CAN_IP_SUCCESS;

  return status;
}

can_ip_status ip_client::set_my_static_ip(can_IPv4 ip, const char *ip_thread_name) {
  can_ip_status status = CAN_IP_SUCCESS;

  if (nx_ip_create(
          &nx_ip,
          (CHAR *)ip_thread_name,
          IP_ADDRESS(ip.ip0, ip.ip1, ip.ip2, ip.ip3),
          IPv4_SUBNETMASK,
          &packet_pool,
          &can_ip_stm32_fdcan_driver,
          &ip_stack_mem_pool,
          sizeof(ip_stack_mem_pool),
          1
      ) != NX_SUCCESS) {
    status = CAN_IP_ERROR;
  }

  if (nx_arp_enable(&nx_ip, arp_cache, sizeof(arp_cache)) != NX_SUCCESS) {
    status = CAN_IP_SUCCESS;
  }

  return status;
}

can_ip_status ip_client::create_UDP_socket(const char *udp_socket_name, uint32_t port) {
  can_ip_status status = CAN_IP_SUCCESS;

  if (!udp_has_enable) {
    if (nx_udp_enable(&nx_ip) != NX_SUCCESS) {
      status = CAN_IP_ERROR;
    }
  }

  if (nx_udp_socket_create(
          &nx_ip,
          &udp_socket,
          (CHAR *)udp_socket_name,
          NX_IP_NORMAL,
          NX_FRAGMENT_OKAY,
          NX_IP_TIME_TO_LIVE,
          QUEUE_SIZE
      ) != NX_SUCCESS) {
    status = CAN_IP_ERROR;
  }

  if (nx_udp_socket_bind(&udp_socket, port, TX_WAIT_FOREVER) != TX_SUCCESS) {
    status = CAN_IP_ERROR;
  }

  nx_packet_allocate(&packet_pool, &packet, NX_UDP_PACKET, TX_WAIT_FOREVER);

  return status;
}

can_ip_status ip_client::create_TCP_socket(const char *tcp_socket_name) {
  can_ip_status status = CAN_IP_SUCCESS;

  if (!tcp_has_enable) {
    if (nx_tcp_enable(&nx_ip) != NX_SUCCESS) {
      status = CAN_IP_ERROR;
    }
  }

  return status;
}

can_ip_status ip_client::write_data(uint8_t *data, uint8_t len) {
  can_ip_status status = CAN_IP_SUCCESS;

  if (nx_packet_data_append(packet, data, len, &packet_pool, TX_WAIT_FOREVER) != TX_SUCCESS) {
    status = CAN_IP_SUCCESS;
  }

  return status;
}

can_ip_status ip_client::send_socket(can_IPv4 ip, uint32_t port) {
  can_ip_status status = CAN_IP_SUCCESS;

  return status;
}

can_ip_status ip_client::receive_socket() {
  can_ip_status status = CAN_IP_SUCCESS;

  return status;
}

}; // namespace can_ip