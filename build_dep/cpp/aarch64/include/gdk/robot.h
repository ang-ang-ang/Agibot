#pragma once

#include <map>
#include <string>
#include <vector>

#include "common/types.h"

namespace agibot {
namespace gdk {

class HalImpl;
class MotionControlImpl;

/// @class RobotBody
/// @brief get robot body state and direct move
/// @details provide robot body related functions
class Robot {
 public:
  Robot();
  ~Robot();

  /// @brief get states
  /// @param key key to get state,input parameter
  /// @param joint_states related joint_states, output parameter
  /// @return GDKRes, success or error
  GDKRes GetJointStates(JointStates& joint_states);

  /// @brief get dual end state
  /// @param key key to get state,input parameter
  /// @param end_state related end_state, output parameter
  /// @return GDKRes, success or error
  GDKRes GetEndState(DualEndState& end_state);

  /// @brief get whole body status
  /// @param whole_body_status related whole_body_status, output parameter
  /// @return GDKRes, success or error
  GDKRes GetWholeBodyStatus(WholeBodyStatus& whole_body_status);

  /// @brief get motion control status
  /// @param status motion control status, output parameter
  /// @return GDKRes, success or error
  GDKRes GetMotionControlStatus(MotionControlStatus& status);

  /// @brief move end effector position
  /// @param joint_states joint states, input parameter
  /// @return GDKRes, success or error
  GDKRes MoveEEPos(const JointStates& joint_states);

  /// @brief move head joint via planning control
  /// @param positions positions, input parameter
  /// @param velocities velocities, input parameter
  /// @return GDKRes, success or error
  GDKRes MoveHeadJoint(const std::vector<double>& positions,
                       const std::vector<double>& velocities);

  /// @brief move waist joint via planning control
  /// @param positions positions, input parameter
  /// @param velocities velocities, input parameter
  /// @return GDKRes, success or error
  GDKRes MoveWaistJoint(const std::vector<double>& positions,
                        const std::vector<double>& velocities);

  /// @brief move arm joint via planning control
  /// @param positions positions, input parameter
  /// @param velocities velocities, input parameter
  /// @param control_group control group, input parameter
  /// @return GDKRes, success or error
  GDKRes MoveArmJoint(const std::vector<double>& positions,
                      const std::vector<double>& velocities,
                      const int control_group);

  /// @brief use joint control request to control robot via planning control, only need call once to
  /// go to target pose
  /// @param joint_control_req joint control request, input parameter
  /// @return GDKRes, success or error
  GDKRes JointControl(const JointControlReq& joint_control_req);

  /// @brief use end effector pose control to servo control robot
  /// @param end_pose end effector pose control, input parameter
  /// @return GDKRes, success or error
  GDKRes EndEffectorPoseControl(const EndEffectorPose& end_pose);

  /// @brief trajectory tracking control from a2d-style request
  /// @param req a2d-style trajectory request
  /// @return GDKRes
  GDKRes TrajTrackingControl(const A2DTrajectoryRequest& req);

  /// @brief set motion control mode
  /// @param control_mode motion control mode, input parameter
  /// @return GDKRes, success or error
  GDKRes SetControlMode(const MotionControlMode& control_mode);

  /// @brief set load information
  /// @param load_info load information, input parameter
  /// @return GDKRes, success or error
  GDKRes SetLoad(const LoadInfo& load_info);

  /// @brief set compliance params for left/right arms
  /// @param left left arm compliance params
  /// @param right right arm compliance params
  /// @param detail extra detail
  /// @return GDKRes
  /// @brief set compliance params (partial by keys)
  /// @param left keys to values for left arm
  /// @param right keys to values for right arm
  /// @param detail extra detail
  /// @return GDKRes
  GDKRes SetComplianceParams(const std::map<std::string, double>& left,
                             const std::map<std::string, double>& right,
                             const std::string& detail = "");

  /// @brief force position control for end-effectors set
  /// @param targets map of target_frame_name -> pose
  /// @return GDKRes
  GDKRes ForcePositionControl(const std::map<std::string, Pose>& targets);

  /// @brief motion plan request (request/response mode)
  /// @param req motion plan request payload
  /// @return GDKRes
  GDKRes MotionPlanRequest(const MotionPlanReq& req);

  /// @brief get chassis power state
  /// @param chassis_power_state chassis power state, output parameter
  /// @return GDKRes, success or error
  GDKRes GetChassisPowerState(ChassisPowerState& chassis_power_state);

  /// @brief get chest power state
  /// @param chest_power_state chest power state, output parameter
  /// @return GDKRes, success or error
  GDKRes GetChestPowerState(ChestPowerState& chest_power_state);

  /// @brief set reference frame poses
  /// @param l_reference_frame_orientation_x left reference frame orientation x
  /// @param l_reference_frame_orientation_y left reference frame orientation y
  /// @param l_reference_frame_orientation_z left reference frame orientation z
  /// @param l_reference_frame_orientation_w left reference frame orientation w
  /// @param r_reference_frame_orientation_x right reference frame orientation x
  /// @param r_reference_frame_orientation_y right reference frame orientation y
  /// @param r_reference_frame_orientation_z right reference frame orientation z
  /// @param r_reference_frame_orientation_w right reference frame orientation w
  /// @return GDKRes, success or error
  GDKRes SetReferenceFramePoses(const double& l_reference_frame_orientation_x, 
                                const double& l_reference_frame_orientation_y, 
                                const double& l_reference_frame_orientation_z, 
                                const double& l_reference_frame_orientation_w, 
                                const double& r_reference_frame_orientation_x, 
                                const double& r_reference_frame_orientation_y, 
                                const double& r_reference_frame_orientation_z, 
                                const double& r_reference_frame_orientation_w);

  /// @brief joint control servo request
  /// @param joint_servo_control_req joint servo control request, input parameter
  /// @param enable_low_latency enable low latency, default is false
  /// @return GDKRes, success or error
  GDKRes JointServoControl(const JointServoControlReq& joint_servo_control_req, bool enable_low_latency = false);  

  /// @brief move head joint servo
  /// @param positions positions, input parameter
  /// @param control_period control period, input parameter
  /// @param enable_low_latency enable low latency, default is false
  /// @return GDKRes, success or error
  GDKRes MoveHeadJointServo(const std::vector<double>& positions,
                             const double control_period,
                             const bool enable_low_latency = false);

  /// @brief move waist joint servo
  /// @param positions positions, input parameter
  /// @param control_period control period, input parameter
  /// @param enable_low_latency enable low latency, default is false
  /// @return GDKRes, success or error
  GDKRes MoveWaistJointServo(const std::vector<double>& positions,
                             const double control_period,
                             const bool enable_low_latency = false);

  /// @brief move arm joint servo
  /// @param positions positions, input parameter
  /// @param control_group control group, input parameter
  /// @param control_period control period, input parameter
  /// @param enable_low_latency enable low latency, default is false
  /// @return GDKRes, success or error
  GDKRes MoveArmJointServo(const std::vector<double>& positions,
                             const double control_period,
                             const int control_group,
                             const bool enable_low_latency = false);
                             
  /// @brief servo control arm position for tx
  /// @param positions positions, input parameter
  /// @param control_group control group, input parameter
  /// @return GDKRes, success or error
  GDKRes ServoControlArmPos(const std::vector<double>& positions,
                            const int control_group);
                              

 private:
  GDKRes Init();

  std::unique_ptr<agibot::gdk::HalImpl> hal_impl_;
  std::unique_ptr<agibot::gdk::MotionControlImpl> motion_control_impl_;
  Pose l_reference_frame_poses{};
  Pose r_reference_frame_poses{};
};
}  // namespace gdk
}  // namespace agibot