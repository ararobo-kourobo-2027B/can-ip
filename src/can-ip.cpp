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

can_ip_status_e can_ip_init() {
  bool fifo0_is_used;
  bool is_can;

#ifdef FDCAN1
  FDCAN_FilterTypeDef filter;
#else
  CAN_FilterTypeDef filter;
#endif

  for (uint8_t i = 0; i < 3; i++) {

    if (can_ip_bus[i] == NULL) {

      filter.FilterType = FDCAN_FILTER_MASK;

      if (can_ip_bus[i]->Init.FrameFormat == FDCAN_FRAME_CLASSIC) {
        filter.IdType      = FDCAN_STANDARD_ID;
        is_can             = true;
        filter.FilterIndex = 0;
        filter.FilterID1   = 0b1 << 10;
        filter.FilterID2   = 0b1 << 10;
      } else if (
          (can_ip_bus[i]->Init.FrameFormat == FDCAN_FRAME_FD_BRS) ||
          (can_ip_bus[i]->Init.FrameFormat = FDCAN_FRAME_FD_NO_BRS)
      ) {
        filter.IdType      = FDCAN_EXTENDED_ID;
        is_can             = false;
        filter.FilterIndex = 0;
        filter.FilterID1   = 0b1 << 25;
        filter.FilterID2   = 0b1 << 25;
      } else {
        return CAN_IP_ERROR;
      }

      if (!fifo0_is_used) {
        filter.FilterConfig = FDCAN_FILTER_TO_RXFIFO0_HP;
      } else {
        filter.FilterConfig = FDCAN_FILTER_TO_RXFIFO1_HP;
      }

      HAL_FDCAN_ConfigFilter(can_ip_bus[i], &filter);

      if (is_can) {
        filter.FilterIndex = 1;
        filter.FilterID1   = 0b11;
      } else {
      }

      if (!fifo0_is_used) {
        filter.FilterConfig = FDCAN_FILTER_TO_RXFIFO0;
      } else {
        filter.FilterConfig = FDCAN_FILTER_TO_RXFIFO1;
      }
      fifo0_is_used = true;
    }
  }
}

can_ip_status_e can_ip_add_bus(CAN_IP_HandleType *can_bus) {
  static uint8_t bus_count;
  can_ip_status_e status = CAN_IP_SUCCESS;

  if (bus_count < 3) {
    can_ip_bus[bus_count] = can_bus;
    bus_count++;
  } else {
    status = CAN_IP_ERROR;
  }

  return status;
}

VOID can_ip_stm32_fdcan_driver() {}

}; // namespace can_ip
