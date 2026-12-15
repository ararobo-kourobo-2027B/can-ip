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

can_ip_status_e ip_client::send() {
  CAN_IP_TxHeaderTypeDef txheader;

  if (can_bus == nullptr) {
    return CAN_IP_ERROR;
  }

  if (CAN_IP_GetTxFifoFreeLevel(can_bus) == 0) {
    return CAN_IP_ERROR;
    // over tx buffer
  }

  txheader.Identifier = frame_id;
  if (can_bus->Init.FrameFormat == FDCAN_FRAME_CLASSIC) {
    txheader.IdType   = CAN_IP_STANDARD_ID;
    txheader.FDFormat = CAN_IP_CLASSIC_CAN;
  } else if (
      (can_bus->Init.FrameFormat == CAN_IP_FRAME_FD_BRS) ||
      (can_bus->Init.FrameFormat == CAN_IP_FRAME_FD_NO_BRS)
  ) {
    txheader.IdType   = CAN_IP_EXTENDED_ID;
    txheader.FDFormat = CAN_IP_FD_CAN;
  } else {
    return CAN_IP_ERROR;
  }
  if (request_frame) {
    txheader.TxFrameType = CAN_IP_REMOTE_FRAME;
  } else {
    txheader.TxFrameType = CAN_IP_DATA_FRAME;
  }
  txheader.DataLength          = dlc_table(frame_size);
  txheader.ErrorStateIndicator = CAN_IP_ESI_ACTIVE;
  txheader.BitRateSwitch       = CAN_IP_BRS_ON;
  txheader.TxEventFifoControl  = CAN_IP_STORE_TX_EVENTS;
  txheader.MessageMarker       = 0;

  if (CAN_IP_AddMessageToTxFifoQ(can_bus, &txheader, frame_data) != HAL_OK) {
    return CAN_IP_ERROR;
  }

  return CAN_IP_SUCCESS;
}

can_ip_status_e ip_client::wait_receive() {
  can_ip_status_e status = CAN_IP_SUCCESS;

  return status;
}

uint16_t ip_client::dlc_table(uint8_t len) {
#ifdef FDCAN1
  if ((len >= FDCAN_DLC_BYTES_0) && (len <= FDCAN_DLC_BYTES_8))
    return len;

  if (len <= FDCAN_DLC_BYTES_12)
    return FDCAN_DLC_BYTES_12;

  if (len <= FDCAN_DLC_BYTES_16)
    return FDCAN_DLC_BYTES_16;

  if (len <= FDCAN_DLC_BYTES_20)
    return FDCAN_DLC_BYTES_20;

  if (len <= FDCAN_DLC_BYTES_24)
    return FDCAN_DLC_BYTES_24;

  if (len <= FDCAN_DLC_BYTES_32)
    return FDCAN_DLC_BYTES_32;

  if (len <= FDCAN_DLC_BYTES_48)
    return FDCAN_DLC_BYTES_48;

  return FDCAN_DLC_BYTES_64;
#else
  if (len <= FDCAN_DLC_BYTES_8) {
    return len;
  } else {
    return FDCAN_DLC_BYTES_8;
  }
#endif
}

can_ip_status_e ip_client::init() {
  can_ip_status_e status = CAN_IP_SUCCESS;

  return status;
}

void ip_client::set_my_bus(CAN_IP_HandleType *present_can_bus) {
  can_bus = present_can_bus;
}

can_IPv4 ip_client::get_my_ip() {
  can_IPv4 ip = {IPv4_DEFAULT_IP};

  return ip;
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