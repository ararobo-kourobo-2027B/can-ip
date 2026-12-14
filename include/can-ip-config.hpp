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

#define STATIC_IPv4_MOTOR_1 192, 168, 1, 1
#define STATIC_IPv4_MOTOR_2 192, 168, 1, 2
#define STATIC_IPv4_MOTOR_3 192, 168, 1, 3
#define STATIC_IPv4_MOTOR_4 192, 168, 1, 4
#define STATIC_IPv4_SERVER  192, 168, 1, 0
#define STATIC_IPv4_WL      192, 168, 1, 5

#define STATIC_ESP_CAN_ID

#define IPv4_SUBNETMASK IPv4_ADDR(255, 255, 255, 00)

#define IP_STACK_MEM_POOL_SIZE  4096
#define PACKET_MEM_POOL_SIZE    1024
#define ARP_CACHE_MEM_POOL_SIZE 1024

#ifdef FDCAN1
#define PAYLOAD_SIZE 64
#define QUEUE_SIZE   64
#else
#define PAYLOAD_SIZE 8
#define QUEUE_SIZE   8
#endif

/*
    11bit
    0bit        : TCP or UDP
    1~2bit      : port
    3~6bit      : ip
    7~9bit      : priority
    10bit       : transmit limitation

    29bit
    0bit        : TCP or UDP
    1~4bit      : port
    5~20bi      : ip
    21~24bit    : priority
    25bit       : transmit limitation


*/
