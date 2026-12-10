/**
 * @file can-ip-server.hpp
 * @author your name (you@domain.com)
 * @brief
 * @version 0.1
 * @date 2026-12-09
 *
 * @copyright Copyright (c) 2026
 *
 */

#pragma once

#include "can-ip-config.hpp"
#include "can-ip-def.hpp"

namespace can_ip {
class ip_server {
  public:
  can_ip_status_e set_ip();
};

} // namespace can_ip
