#pragma once

#include <cstdint>

namespace agibot {
namespace gdk {

/// @class Clock
/// @brief get timestamp
/// @details provide nanosecond and second timestamp
class Clock {
 public:
  /// @brief get current timestamp (nanosecond)
  /// @return nanosecond timestamp
  static uint64_t NowNs();
  /// @brief get current timestamp (second)
  /// @return second timestamp
  static double NowSec();
};

}  // namespace gdk
}  // namespace agibot
