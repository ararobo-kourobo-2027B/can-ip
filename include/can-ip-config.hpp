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
#include "main.h"

#define IPv4_DEFAULT_IP    192, 168, 0, 0
#define STATIC_IPv4_SERVER 192, 168, 0, 1

#define STATIC_ESP_CAN_ID

constexpr uint32_t IPv4_SUBNETMASK = can_ip::IPv4_ADDR(255, 255, 255, 0);

constexpr uint32_t IP_STACK_MEM_POOL_SIZE  = 4096;
constexpr uint32_t PACKET_MEM_POOL_SIZE    = 1024;
constexpr uint32_t ARP_CACHE_MEM_POOL_SIZE = 1024;

#ifdef FDCAN1
constexpr uint32_t PAYLOAD_SIZE = 64;
constexpr uint32_t QUEUE_SIZE   = 64;
#else
constexpr uint32_t PAYLOAD_SIZE 8
constexpr uint32_t QUEUE_SIZE   8
#endif

constexpr uint32_t CAN_IP_ACK = 0x0808;
constexpr uint32_t CAN_IP_NAK = 0x8080;

/*
    11bit
    0bit        : TCP or UDP
    1~8bit      : ip
    9bit        : disable client transmit
    10bit       : initialization packet

    29bit
    0bit        : TCP or UDP
    1~8bit      : ip
    9~24bit     : port
    25bit       : disable client transmit
    26bit       : initialization packet

*/

constexpr uint32_t CAN_IP_ID_TCP           = 0b0;
constexpr uint32_t CAN_IP_ID_UDP           = 0b1;
constexpr uint32_t CAN_IP_ID_PROTOCOL_MASK = 0b1;
constexpr uint32_t CAN_IP_ID_IP            = 1;
constexpr uint32_t CAN_IP_ID_IP_MASK       = (uint32_t)(0xFF << CAN_IP_ID_IP);

constexpr uint32_t CAN_IP_FD_ID_PORT               = 9;
constexpr uint32_t CAN_IP_FD_ID_PORT_MASK          = (uint32_t)(0xFFFF << CAN_IP_FD_ID_PORT);
constexpr uint32_t CAN_IP_FD_ID_STOP_TRANSMIT      = 25;
constexpr uint32_t CAN_IP_FD_ID_STOP_TRANSMIT_MASK = (uint32_t)(0x1 << CAN_IP_FD_ID_STOP_TRANSMIT);
constexpr uint32_t CAN_IP_FD_ID_INIT_PACKET        = 26;
constexpr uint32_t CAN_IP_FD_ID_INIT_PACKET_MASK   = (uint32_t)(0x1 << CAN_IP_FD_ID_INIT_PACKET);
// FDCAN ID
constexpr uint32_t CAN_IP_CC_ID_STOP_TRANSMIT      = 9;
constexpr uint32_t CAN_IP_CC_ID_STOP_TRANSMIT_MASK = (uint32_t)(0x1 << CAN_IP_CC_ID_STOP_TRANSMIT);
constexpr uint32_t CAN_IP_CC_ID_INIT_PACKET        = 10;
constexpr uint32_t CAN_IP_CC_ID_INIT_PACKET_MASK   = (uint32_t)(0x1 << CAN_IP_CC_ID_INIT_PACKET);
// Classic CAN ID
