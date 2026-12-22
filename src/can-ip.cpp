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
CAN_IP_HandleType *can_ip_bus[CAN_IP_MAX_BUS];
can_fifo_e can_fifo[CAN_IP_MAX_BUS];
RNG_HandleTypeDef *rng;

static can_ip_status_e init_single_bus(uint8_t i);
static can_ip_status_e setting_default_id(CAN_IP_FilterTypeDef *filter, uint8_t frame_type);

/**
 * @brief
 *
 * @param hrng
 * @return can_ip_status_e
 */
can_ip_status_e init(RNG_HandleTypeDef *hrng) {

  if (hrng == NULL) {
    return can_ip_status_e::CAN_IP_ERROR;
  }
  rng = hrng;

  for (uint8_t i = 0; i < CAN_IP_MAX_BUS; i++) {

    if (can_ip_bus[i] == nullptr) {
      continue;
    }
    if (init_single_bus(i) != can_ip_status_e::CAN_IP_SUCCESS) {
      return can_ip_status_e::CAN_IP_ERROR;
    }
  }

  return can_ip_status_e::CAN_IP_SUCCESS;
}

/**
 * @brief
 *
 * @param i
 * @return can_ip_status_e
 */
can_ip_status_e init_single_bus(uint8_t i) {
  uint8_t frame_type;
  CAN_IP_FilterTypeDef filter{};

  filter.FilterType = CAN_IP_FILTER_MASK; // filter is mask type

  if (can_ip_bus[i]->Init.FrameFormat == CAN_IP_FRAME_CLASSIC) {
    filter.IdType = CAN_IP_STANDARD_ID;
    frame_type    = CAN_IP_CC_CAN_MODE;

  } // 11bit cc can standart id
  else if (
      (can_ip_bus[i]->Init.FrameFormat == CAN_IP_FRAME_FD_BRS) ||
      (can_ip_bus[i]->Init.FrameFormat == CAN_IP_FRAME_FD_NO_BRS)
  ) {
    filter.IdType = CAN_IP_EXTENDED_ID;
    frame_type    = CAN_IP_FD_CAN_MODE;

  } // 29bit fd can extended id
  else {
    return can_ip_status_e::CAN_IP_ERROR;
  } // frameformat error

  if (can_fifo[i] == can_fifo_e::fifo0) {
    filter.FilterConfig = CAN_IP_FILTER_TO_RXFIFO0;

  } // bus number i use fifo0
  else if (can_fifo[i] == can_fifo_e::fifo1) {
    filter.FilterConfig = CAN_IP_FILTER_TO_RXFIFO1;

  } // bus number i use fifo1
  else {
    return can_ip_status_e::CAN_IP_ERROR;
  } // fifo value error

  setting_default_id(&filter, frame_type);
  if (CAN_IP_ConfigFilter(can_ip_bus[i], &filter) != HAL_OK) {
    return can_ip_status_e::CAN_IP_ERROR;
  }

  CAN_IP_ConfigGlobalFilter(
      can_ip_bus[i], CAN_IP_REJECT, CAN_IP_REJECT, CAN_IP_REJECT_REMOTE, CAN_IP_REJECT_REMOTE
  );
  // discard unassigned IDs

  if (can_fifo[i] == can_fifo_e::fifo0) {
    CAN_IP_ConfigRxFifoOverwrite(can_ip_bus[i], CAN_IP_RX_FIFO0, CAN_IP_RX_FIFO_OVERWRITE);
    // rxbuffer overwrite

    CAN_IP_ConfigTimeoutCounter(can_ip_bus[i], CAN_IP_TIMEOUT_RX_FIFO0, 10000);
    // timeout over 100hz

  } else if (can_fifo[i] == can_fifo_e::fifo1) {
    CAN_IP_ConfigRxFifoOverwrite(can_ip_bus[i], CAN_IP_RX_FIFO1, CAN_IP_RX_FIFO_OVERWRITE);
    // rxbuffer overwrite

    CAN_IP_ConfigTimeoutCounter(can_ip_bus[i], CAN_IP_TIMEOUT_RX_FIFO1, 10000);
    // timeout over 100hz
  }
  CAN_IP_EnableTimeoutCounter(can_ip_bus[i]);
  // enable timeout counter

  // CAN_IP_ConfigTimestampCounter(can_ip_bus[i], CAN_IP_TIMESTAMP_PRESC_1);
  // settings timestamp prescaler 1
  // CAN_IP_EnableTimestampCounter(can_ip_bus[i], CAN_IP_TIMESTAMP_INTERNAL);
  // enable timestamp counter

  // HAL_FDCAN_ConfigTxDelayCompensation(can_ip_bus[i], TDC_OFFSET, 0);

  CAN_IP_Start(can_ip_bus[i]);
  // start can

  CAN_IP_ActivateNotification(can_ip_bus[i], CAN_IP_IT_TIMEOUT_OCCURRED, 0);
  // timeout event

  // CAN_IP_ActivateNotification(can_ip_bus[i], CAN_IP_IT_TIMESTAMP_WRAPAROUND, 0);
  // over timestamp counter event

  if (can_fifo[i] == can_fifo_e::fifo0) {
    CAN_IP_ActivateNotification(can_ip_bus[i], CAN_IP_IT_RX_FIFO0_NEW_MESSAGE, 0);
    // rx fifo new data and lost data event
  } else if (can_fifo[i] == can_fifo_e::fifo1) {
    CAN_IP_ActivateNotification(can_ip_bus[i], CAN_IP_IT_RX_FIFO1_NEW_MESSAGE, 0);
    // rx fifo new data and lost data event
  } else {
    return can_ip_status_e::CAN_IP_ERROR;
  }

  return can_ip_status_e::CAN_IP_SUCCESS;
}

/**
 * @brief
 *
 * @param can_bus
 * @param fifo
 * @return can_ip_status_e
 */
can_ip_status_e add_bus(CAN_IP_HandleType *can_bus, can_fifo_e fifo) {
  static uint8_t bus_count;
  can_ip_status_e status = can_ip_status_e::CAN_IP_SUCCESS;

  if (bus_count < CAN_IP_MAX_BUS) {
    can_ip_bus[bus_count] = can_bus;
    can_fifo[bus_count]   = fifo;
    bus_count++;
  } else {
    status = can_ip_status_e::CAN_IP_ERROR;
  }

  return status;
}

/**
 * @brief Set the ting default id object
 *
 * @param filter
 * @param frame_type
 * @return can_ip_status_e
 */
can_ip_status_e setting_default_id(CAN_IP_FilterTypeDef *filter, uint8_t frame_type) {
  filter->FilterIndex = CAN_IP_PROTOCOL_DEFAULT_FILTERINDEX;
  // Filter index number
  if (frame_type == CAN_IP_CC_CAN_MODE) {
    filter->FilterID2 = 0;
    // FilterID2 is mask
    filter->FilterID1 = 0;
    // FilterID1 is target
  } else if (frame_type == CAN_IP_FD_CAN_MODE) {
    filter->FilterID2 = 0;
    // FilterID2 is mask
    filter->FilterID1 = 0;
    // FilterID1 is target
  } else {
    return can_ip_status_e::CAN_IP_ERROR;
    // frame error
  }

  return can_ip_status_e::CAN_IP_SUCCESS;
}

CAN_IP_HandleType *present_bus(uint8_t count_number) {
  if (count_number >= CAN_IP_MAX_BUS) {
    return nullptr;
  }
  if (count_number == 0) {
    return nullptr;
  }

  return can_ip_bus[count_number - 1];
}

__weak void client_TimeoutOccurredCallback(CAN_IP_HandleType *can_ip_bus) {}
__weak void client_RxFifo0Callback(CAN_IP_HandleType *can_ip_bus, uint32_t RxFifo0ITs) {}
__weak void client_RxFifo1Callback(CAN_IP_HandleType *can_ip_bus, uint32_t RxFifo1ITs) {}

__weak void server_TimeoutOccurredCallback(CAN_IP_HandleType *can_ip_bus) {}
__weak void server_RxFifo0Callback(CAN_IP_HandleType *can_ip_bus, uint32_t RxFifo0ITs) {}
__weak void server_RxFifo1Callback(CAN_IP_HandleType *can_ip_bus, uint32_t RxFifo1ITs) {}

} // namespace can_ip

extern "C" {
#ifdef FDCAN1
void HAL_FDCAN_TimestampWraparoundCallback(FDCAN_HandleTypeDef *hfdcan) {
  if ((hfdcan == can_ip::can_ip_bus[0]) || (hfdcan == can_ip::can_ip_bus[1]) ||
      (hfdcan == can_ip::can_ip_bus[2])) {
    CAN_IP_ResetTimestampCounter(hfdcan);
  }
  // reset timestamp event
}

void HAL_FDCAN_TimeoutOccurredCallback(FDCAN_HandleTypeDef *hfdcan) {
  can_ip::client_TimeoutOccurredCallback(hfdcan);
  can_ip::server_TimeoutOccurredCallback(hfdcan);
  // timeout event
}

void HAL_FDCAN_RxFifo0Callback(FDCAN_HandleTypeDef *hfdcan, uint32_t RxFifo0ITs) {
  can_ip::client_RxFifo0Callback(hfdcan, RxFifo0ITs);
  can_ip::server_RxFifo0Callback(hfdcan, RxFifo0ITs);
  // rx new data and losta data event
}

void HAL_FDCAN_RxFifo1Callback(FDCAN_HandleTypeDef *hfdcan, uint32_t RxFifo1ITs) {
  can_ip::client_RxFifo1Callback(hfdcan, RxFifo1ITs);
  can_ip::server_RxFifo1Callback(hfdcan, RxFifo1ITs);
  // rx new data and losta data event
}

#else

#endif
}
