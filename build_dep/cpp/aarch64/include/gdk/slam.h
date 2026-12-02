#pragma once

#include "common/types.h"

namespace agibot {
namespace gdk {

class SlamImpl;

/// @class Slam
/// @brief slmultaneous localization and mapping
/// @details provide slmultaneous localization and mapping related functions
class Slam {
 public:
  Slam();
  ~Slam();
  /// @brief start mapping
  /// @return GDKRes, success or error
  GDKRes StartMapping();

  /// @brief stop mapping
  /// @return GDKRes, success or error
  GDKRes StopMapping();

  /// @brief cancel mapping
  /// @return GDKRes, success or error
  GDKRes CancelMapping();

  /// @brief record current pose specific location
  /// @return GDKRes, success or error
  GDKRes RecordSpecLoc();

  /// @brief get odometry information when slam or pnc is running
  /// @param odom_info odometry information, output parameter
  /// @return GDKRes, success or error
  GDKRes GetOdomInfo(OdomInfo& odom_info);

  /// @brief get slam state
  /// @param state slam state, output parameter
  /// @return GDKRes, success or error
  GDKRes GetSlamState(uint32_t& state);

  /// @brief get current pose
  /// @param pose current pose, output parameter
  /// @return GDKRes, success or error
  GDKRes GetCurrPose(Pose& pose);

 private:
  GDKRes Init();

  std::unique_ptr<agibot::gdk::SlamImpl> slam_impl_;
};
}  // namespace gdk
}  // namespace agibot
