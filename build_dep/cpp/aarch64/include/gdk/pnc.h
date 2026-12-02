#pragma once

#include "common/types.h"

namespace agibot {
namespace gdk {

class PncImpl;

/// @class Pnc
/// @brief plannning and control, after build map
/// @details provide plannning and control related functions
class Pnc {
 public:
  Pnc();
  ~Pnc();

  /// @brief normal navigation
  /// @param navi_req navigation request, input parameter
  /// @return GDKRes, success or error
  GDKRes NormalNavi(const NaviReq& navi_req);

  /// @brief high precision navigation
  /// @param navi_req navigation request, input parameter
  /// @return GDKRes, success or error
  GDKRes HighPrecisionNavi(const NaviReq& navi_req);

  /// @brief relative move
  /// @param navi_req navigation request, input parameter
  /// @return GDKRes, success or error
  GDKRes RelativeMove(const NaviReq& navi_req);

  /// @brief cancel current navigation task
  /// @return GDKRes, success or error
  GDKRes CancelTask(uint32_t task_id);

  /// @brief pause current navigation task
  /// @return GDKRes, success or error
  GDKRes PauseTask(uint32_t task_id);

  /// @brief resume current navigation task
  /// @return GDKRes, success or error
  GDKRes ResumeTask(uint32_t task_id);

  /// @brief get current navigation task state
  /// @param task_state task state, output parameter
  /// @return GDKRes, success or error
  GDKRes GetTaskState(PNCTaskState& task_state);

  /// @brief move chassis
  /// @param twist twist, input parameter
  /// @return GDKRes, success or error
  GDKRes MoveChassis(const Twist& twist);

  /// @brief request chassis control
  /// @param control_mode control mode, input parameter
  /// @return GDKRes, success or error
  GDKRes RequestChassisControl(int32_t control_mode);

 private:
  GDKRes Init();

  std::unique_ptr<agibot::gdk::PncImpl> pnc_impl_;
};

}  // namespace gdk
}  // namespace agibot
