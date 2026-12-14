/**
 * @file can-ip.cpp
 * @author your name (you@domain.com)
 * @brief
 * @version 0.1
 * @date 2026-12-09
 *
 * @copyright Copyright (c) 2026
 *
 */

#include "can-ip.hpp"

namespace can_ip {
CAN_IP_HandleType *can_ip_bus[3];
can_fifo_e can_fifo[3];

can_ip_status_e init() {
  uint8_t frame_type;
  CAN_IP_FilterTypeDef filter;

  for (uint8_t i = 0; i < 3; i++) {

    if (can_ip_bus[i] != NULL) {

      filter.FilterType = CAN_IP_FILTER_MASK;
      // filter is mask type

      if (can_ip_bus[i]->Init.FrameFormat == CAN_IP_FRAME_CLASSIC) {
        filter.IdType = CAN_IP_STANDARD_ID;
        frame_type    = CAN_IP_CC_CAN;
        // 11bit cc can standart id
      } else if (
          (can_ip_bus[i]->Init.FrameFormat == CAN_IP_FRAME_FD_BRS) ||
          (can_ip_bus[i]->Init.FrameFormat = CAN_IP_FRAME_FD_NO_BRS)
      ) {
        filter.IdType = CAN_IP_EXTENDED_ID;
        frame_type    = CAN_IP_FD_CAN;
        // 29bit fd can extended id
      } else {
        return CAN_IP_ERROR;
        // frameformat error
      }
      // select the id type to use

      setting_stop_transmit_id(&filter, frame_type, can_fifo[i]);
      HAL_FDCAN_ConfigFilter(can_ip_bus[i], &filter);

      setting_init_packet_id(&filter, frame_type, can_fifo[i]);
      HAL_FDCAN_ConfigFilter(can_ip_bus[i], &filter);

      //
    }
  }

  return CAN_IP_SUCCESS;
}

can_ip_status_e add_bus(CAN_IP_HandleType *can_bus, can_fifo_e fifo) {
  static uint8_t bus_count;
  can_ip_status_e status = CAN_IP_SUCCESS;

  if (bus_count < 3) {
    can_ip_bus[bus_count] = can_bus;
    can_fifo[bus_count]   = fifo;
    bus_count++;
  } else {
    status = CAN_IP_ERROR;
  }

  return status;
}

can_ip_status_e
setting_stop_transmit_id(CAN_IP_FilterTypeDef *filter, uint8_t frame_type, can_fifo_e can_fifo) {
  switch (can_fifo) {
  case can_fifo_e::fifo0:
    filter->FilterConfig = CAN_IP_FILTER_TO_RXFIFO0_HP;
    // bus number i use fifo0
    break;

  case can_fifo_e::fifo1:
    filter->FilterConfig = CAN_IP_FILTER_TO_RXFIFO1_HP;
    // bus number i use fifo1
    break;

  default:
    return CAN_IP_ERROR;
    // fifo value error
  }
  // select the fifo

  //
  filter->FilterIndex = 0;
  // Filter index number
  if (frame_type == CAN_IP_CC_CAN) {
    filter->FilterID2 = (1 << CAN_IP_CC_ID_STOP_TRANSMIT);
    // FilterID2 is mask
    filter->FilterID1 = (1 << CAN_IP_CC_ID_STOP_TRANSMIT);
    // FilterID1 is target
  } else if (frame_type = CAN_IP_FD_CAN) {
    filter->FilterID2 = (1 << CAN_IP_FD_ID_STOP_TRANSMIT);
    // FilterID2 is mask
    filter->FilterID1 = (1 << CAN_IP_FD_ID_STOP_TRANSMIT);
    // FilterID1 is target
  } else {
    return CAN_IP_ERROR;
    // frame error
  }

  return CAN_IP_SUCCESS;
}

can_ip_status_e
setting_init_packet_id(CAN_IP_FilterTypeDef *filter, uint8_t frame_type, can_fifo_e can_fifo) {
  switch (can_fifo) {
  case can_fifo_e::fifo0:
    filter->FilterConfig = CAN_IP_FILTER_TO_RXFIFO0_HP;
    // bus number i use fifo0
    break;

  case can_fifo_e::fifo1:
    filter->FilterConfig = CAN_IP_FILTER_TO_RXFIFO1_HP;
    // bus number i use fifo1
    break;

  default:
    return CAN_IP_ERROR;
    // fifo value error
  }
  // select the fifo

  //
  filter->FilterIndex = 1;
  // Filter index number
  if (frame_type == CAN_IP_CC_CAN) {
    filter->FilterID2 = (1 << CAN_IP_CC_ID_INIT_PACKET);
    // FilterID2 is mask
    filter->FilterID1 = (1 << CAN_IP_CC_ID_INIT_PACKET);
    // FilterID1 is target
  } else if (frame_type = CAN_IP_FD_CAN) {
    filter->FilterID2 = (1 << CAN_IP_FD_ID_INIT_PACKET);
    // FilterID2 is mask
    filter->FilterID1 = (1 << CAN_IP_FD_ID_INIT_PACKET);
    // FilterID1 is target
  } else {
    return CAN_IP_ERROR;
    // frame error
  }

  return CAN_IP_SUCCESS;
}

}; // namespace can_ip
