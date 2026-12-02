#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "gdk/gdk.h"

namespace py = pybind11;

namespace {
agibot::gdk::MotionPlanType StringToMotionPlanType(const std::string &str) {
  using agibot::gdk::MotionPlanType;
  if (str == "PLAN_JOINT_SPACE")
    return MotionPlanType::PLAN_JOINT_SPACE;
  if (str == "PLAN_CARTESIAN_SPACE")
    return MotionPlanType::PLAN_CARTESIAN_SPACE;
  if (str == "INTERP_JOINT_SPACE")
    return MotionPlanType::INTERP_JOINT_SPACE;
  if (str == "INTERP_CARTESIAN_SPACE")
    return MotionPlanType::INTERP_CARTESIAN_SPACE;
  throw std::invalid_argument("Unknown MotionPlanType: " + str);
}
} // namespace

void bind_robot(py::module &m) {
  py::class_<agibot::gdk::Robot>(m, "Robot")
      .def(py::init<>())
      .def("get_joint_states",
           [](agibot::gdk::Robot &self) {
             agibot::gdk::JointStates joint_states;
             auto res = self.GetJointStates(joint_states);
             if (res == agibot::gdk::GDKRes::kSuccess) {
               // joint_states 转换为 dict
               py::dict joint_states_dict;
               joint_states_dict["timestamp"] = joint_states.timestamp;
               joint_states_dict["nums"] = joint_states.nums;
               py::list states_list;
               for (const auto &state : joint_states.states) {
                 py::dict state_dict;
                 state_dict["name"] = state.name;
                 state_dict["mode"] = state.mode;
                 state_dict["position"] = state.position;
                 state_dict["velocity"] = state.velocity;
                 state_dict["effort"] = state.effort;
                 state_dict["motor_position"] = state.motor_position;
                 state_dict["motor_velocity"] = state.motor_velocity;
                 state_dict["motor_current"] = state.motor_current;
                 state_dict["error_code"] = state.error_code;
                 states_list.append(state_dict);
               }
               joint_states_dict["states"] = states_list;

               return joint_states_dict;

             } else {
               throw std::runtime_error("Failed to get joint states");
             }
           })
      .def("get_whole_body_status",
           [](agibot::gdk::Robot &self) {
             agibot::gdk::WholeBodyStatus whole_body_status;
             auto res = self.GetWholeBodyStatus(whole_body_status);
             if (res == agibot::gdk::GDKRes::kSuccess) {
               // whole_body_status 转换为 dict
               py::dict whole_body_status_dict;
               whole_body_status_dict["timestamp"] =
                   whole_body_status.timestamp;
               whole_body_status_dict["right_arm_error"] =
                   whole_body_status.right_arm_error;
               whole_body_status_dict["left_arm_error"] =
                   whole_body_status.left_arm_error;
               whole_body_status_dict["right_arm_control"] =
                   whole_body_status.right_arm_control;
               whole_body_status_dict["left_arm_control"] =
                   whole_body_status.left_arm_control;
               whole_body_status_dict["right_arm_estop"] =
                   whole_body_status.right_arm_estop;
               whole_body_status_dict["left_arm_estop"] =
                   whole_body_status.left_arm_estop;
               whole_body_status_dict["right_end_error"] =
                   whole_body_status.right_end_error;
               whole_body_status_dict["left_end_error"] =
                   whole_body_status.left_end_error;
               whole_body_status_dict["right_end_model"] =
                   whole_body_status.right_end_model;
               whole_body_status_dict["left_end_model"] =
                   whole_body_status.left_end_model;
               whole_body_status_dict["waist_error"] =
                   whole_body_status.waist_error;
               whole_body_status_dict["lift_error"] =
                   whole_body_status.lift_error;
               whole_body_status_dict["neck_error"] =
                   whole_body_status.neck_error;
               whole_body_status_dict["chassis_error"] =
                   whole_body_status.chassis_error;
               return whole_body_status_dict;
             } else {
               throw std::runtime_error("Failed to get whole body status");
             }
           })
      .def("get_end_state",
           [](agibot::gdk::Robot &self) {
             agibot::gdk::DualEndState end_state;
             auto res = self.GetEndState(end_state);
             if (res == agibot::gdk::GDKRes::kSuccess) {
               // end_state 转换为 dict
               py::dict end_state_dict;
               // left_end_state
               py::dict left_end_state_dict;
               left_end_state_dict["controlled"] =
                   end_state.left_end_state.controlled;
               left_end_state_dict["type"] = end_state.left_end_state.type;
               left_end_state_dict["names"] = end_state.left_end_state.names;
               py::list left_states_list;
               for (const auto &state : end_state.left_end_state.end_states) {
                 py::dict state_dict;
                 state_dict["id"] = state.id;
                 state_dict["enable"] = state.enable;
                 state_dict["position"] = state.position;
                 state_dict["velocity"] = state.velocity;
                 state_dict["effort"] = state.effort;
                 state_dict["current"] = state.current;
                 state_dict["voltage"] = state.voltage;
                 state_dict["temperature"] = state.temperature;
                 state_dict["status"] = state.status;
                 state_dict["err_code"] = state.err_code;
                 left_states_list.append(state_dict);
               }
               left_end_state_dict["end_states"] = left_states_list;
               end_state_dict["left_end_state"] = left_end_state_dict;

               // right_end_state
               py::dict right_end_state_dict;
               right_end_state_dict["controlled"] =
                   end_state.right_end_state.controlled;
               right_end_state_dict["type"] = end_state.right_end_state.type;
               right_end_state_dict["names"] = end_state.right_end_state.names;
               py::list right_states_list;
               for (const auto &state : end_state.right_end_state.end_states) {
                 py::dict state_dict;
                 state_dict["id"] = state.id;
                 state_dict["enable"] = state.enable;
                 state_dict["position"] = state.position;
                 state_dict["velocity"] = state.velocity;
                 state_dict["effort"] = state.effort;
                 state_dict["current"] = state.current;
                 state_dict["voltage"] = state.voltage;
                 state_dict["temperature"] = state.temperature;
                 state_dict["status"] = state.status;
                 state_dict["err_code"] = state.err_code;
                 right_states_list.append(state_dict);
               }
               right_end_state_dict["end_states"] = right_states_list;
               end_state_dict["right_end_state"] = right_end_state_dict;
               return end_state_dict;
             } else {
               throw std::runtime_error("Failed to get end state");
             }
           })
      .def("move_ee_pos",
           [](agibot::gdk::Robot &self, const agibot::gdk::JointStates &joint_states) {
             auto res = self.MoveEEPos(joint_states);
             if (res == agibot::gdk::GDKRes::kSuccess) {
               return 0;
             } else {
               throw std::runtime_error("Failed to move end effector position");
             }
           })
      .def("move_head_joint",
           [](agibot::gdk::Robot &self, py::list &positions,
              py::list &velocities) {
             std::vector<double> head_positions;
             for (const auto &position : positions) {
               head_positions.push_back(position.cast<double>());
             }
             std::vector<double> head_velocities;
             for (const auto &velocity : velocities) {
               head_velocities.push_back(velocity.cast<double>());
             }
             auto res = self.MoveHeadJoint(head_positions, head_velocities);
             if (res == agibot::gdk::GDKRes::kSuccess) {
               return 0;
             } else {
               throw std::runtime_error("Failed to move head");
             }
           })
      .def("move_waist_joint",
           [](agibot::gdk::Robot &self, py::list &positions,
              py::list &velocities) {
             std::vector<double> waist_positions;
             for (const auto &position : positions) {
               waist_positions.push_back(position.cast<double>());
             }
             std::vector<double> waist_velocities;
             for (const auto &velocity : velocities) {
               waist_velocities.push_back(velocity.cast<double>());
             }
             auto res = self.MoveWaistJoint(waist_positions, waist_velocities);
             if (res == agibot::gdk::GDKRes::kSuccess) {
               return 0;
             } else {
               throw std::runtime_error("Failed to move waist");
             }
           })
      .def("move_arm_joint",
           [](agibot::gdk::Robot &self, py::list &positions,
              py::list &velocities, const int control_group) {
             std::vector<double> arm_positions;
             for (const auto &position : positions) {
               arm_positions.push_back(position.cast<double>());
             }
             std::vector<double> arm_velocities;
             for (const auto &velocity : velocities) {
               arm_velocities.push_back(velocity.cast<double>());
             }
             auto res = self.MoveArmJoint(arm_positions, arm_velocities, control_group);
             if (res == agibot::gdk::GDKRes::kSuccess) {
               return 0;
             } else {
               throw std::runtime_error("Failed to move arm");
             }
           })
      .def("get_motion_control_status",
           [](agibot::gdk::Robot &self) {
             agibot::gdk::MotionControlStatus status;
             auto res = self.GetMotionControlStatus(status);
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("GetMotionControlStatus failed");
             }
             return status;
           })
      .def("end_effector_pose_control",
           [](agibot::gdk::Robot &self,
              const agibot::gdk::EndEffectorPose &end_pose) {
             auto res = self.EndEffectorPoseControl(end_pose);
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("EndEffectorPoseControl failed");
             }
             return 0;
           })
      .def("joint_control_request",
           [](agibot::gdk::Robot &self,
              const agibot::gdk::JointControlReq &req) {
             auto res = self.JointControl(req);
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("JointControl failed");
             }
             return 0;
           })
      .def(
          "trajectory_tracking_control",
          [](agibot::gdk::Robot &self, uint64_t infer_timestamp,
             py::dict robot_states, py::list robot_actions,
             const std::string &robot_link, double trajectory_reference_time) {
            using namespace agibot::gdk;
            (void)infer_timestamp;
            (void)robot_states;
            A2DTrajectoryRequest req;
            req.robot_link = robot_link;
            req.trajectory_reference_time = trajectory_reference_time;

            auto to_vec = [](const py::list &lst) {
              std::vector<double> v;
              v.reserve(lst.size());
              for (auto &it : lst)
                v.push_back(py::cast<double>(it));
              return v;
            };

            for (auto &action_any : robot_actions) {
              auto action = py::cast<py::dict>(action_any);
              A2DTrajectoryAction a;
              if (action.contains("left_arm")) {
                auto item = py::cast<py::dict>(action["left_arm"]);
                if (item.contains("control_type"))
                  a.left_arm.control_type =
                      py::cast<std::string>(item["control_type"]);
                if (item.contains("action_data"))
                  a.left_arm.action_data =
                      to_vec(item["action_data"].cast<py::list>());
              }
              if (action.contains("right_arm")) {
                auto item = py::cast<py::dict>(action["right_arm"]);
                if (item.contains("control_type"))
                  a.right_arm.control_type =
                      py::cast<std::string>(item["control_type"]);
                if (item.contains("action_data"))
                  a.right_arm.action_data =
                      to_vec(item["action_data"].cast<py::list>());
              }
              if (action.contains("head")) {
                auto item = py::cast<py::dict>(action["head"]);
                if (item.contains("control_type"))
                  a.head.control_type =
                      py::cast<std::string>(item["control_type"]);
                if (item.contains("action_data"))
                  a.head.action_data =
                      to_vec(item["action_data"].cast<py::list>());
              }
              if (action.contains("waist")) {
                auto item = py::cast<py::dict>(action["waist"]);
                if (item.contains("control_type"))
                  a.waist.control_type =
                      py::cast<std::string>(item["control_type"]);
                if (item.contains("action_data"))
                  a.waist.action_data =
                      to_vec(item["action_data"].cast<py::list>());
              }
              if (action.contains("left_effector")) {
                auto item = py::cast<py::dict>(action["left_effector"]);
                if (item.contains("control_type"))
                  a.left_effector.control_type =
                      py::cast<std::string>(item["control_type"]);
                if (item.contains("action_data"))
                  a.left_effector.action_data =
                      to_vec(item["action_data"].cast<py::list>());
              }
              if (action.contains("right_effector")) {
                auto item = py::cast<py::dict>(action["right_effector"]);
                if (item.contains("control_type"))
                  a.right_effector.control_type =
                      py::cast<std::string>(item["control_type"]);
                if (item.contains("action_data"))
                  a.right_effector.action_data =
                      to_vec(item["action_data"].cast<py::list>());
              }
              req.actions.push_back(std::move(a));
            }

            auto res = self.TrajTrackingControl(req);
            if (res != agibot::gdk::GDKRes::kSuccess) {
              throw std::runtime_error("TrajTrackingControl failed");
            }
            return 0;
          },
          py::arg("infer_timestamp"), py::arg("robot_states"),
          py::arg("robot_actions"),
          py::arg("robot_link") = std::string("base_link"),
          py::arg("trajectory_reference_time") = 1.0)
      .def("set_control_mode",
           [](agibot::gdk::Robot &self,
              const agibot::gdk::MotionControlMode &control_mode) {
             auto res = self.SetControlMode(control_mode);
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("SetControlMode failed");
             }
             return 0;
           })
      .def(
          "set_load",
          [](agibot::gdk::Robot &self, const agibot::gdk::LoadInfo &load_info) {
            auto res = self.SetLoad(load_info);
            if (res != agibot::gdk::GDKRes::kSuccess) {
              throw std::runtime_error("SetLoad failed");
            }
            return 0;
          })
      .def(
          "set_compliance_params",
          [](agibot::gdk::Robot &self,
             const std::map<std::string, double> &left,
             const std::map<std::string, double> &right,
             const std::string &detail) {
            auto res = self.SetComplianceParams(left, right, detail);
            if (res != agibot::gdk::GDKRes::kSuccess) {
              throw std::runtime_error("SetComplianceParams failed");
            }
            return 0;
          },
          py::arg("left"), py::arg("right"),
          py::arg("detail") = std::string(""))
      .def(
          "force_position_control",
          [](agibot::gdk::Robot &self,
             const std::map<std::string, agibot::gdk::Pose> &targets) {
            auto res = self.ForcePositionControl(targets);
            if (res != agibot::gdk::GDKRes::kSuccess) {
              throw std::runtime_error("ForcePositionControl failed");
            }
            return 0;
          },
          py::arg("targets"));

  // MotionPlanRequest (dict-style, scheme-b like TrajTrackingControl)
  m.attr("Robot").cast<py::class_<agibot::gdk::Robot>>().def(
      "motion_plan_request",
      [](agibot::gdk::Robot &self, py::list robot_actions,
         const std::string &robot_link, const std::string &move_type,
         double trajectory_reference_time, double timeout,
         bool enable_env_collision, bool enable_self_collision,
         bool enable_com_check, int log_level) {
        using namespace agibot::gdk;

        // Defaults (aligned with user requirements)
        MotionPlanReq req;
        req.input_type = static_cast<uint8_t>(PlanInputType::INPUT_GDK);
        req.type = static_cast<uint8_t>(StringToMotionPlanType(move_type));
        req.time_parametization = static_cast<uint8_t>(TimeParam::SCALED_TIME);
        req.time = trajectory_reference_time;
        req.timeout = timeout;
        req.log_level = static_cast<uint8_t>(log_level);
        req.enable_env_collision = enable_env_collision;
        req.enable_self_collision = enable_self_collision;
        req.enable_com_check = enable_com_check;

        auto to_vec = [](const py::list &lst) {
          std::vector<double> v;
          v.reserve(lst.size());
          for (auto &it : lst)
            v.push_back(py::cast<double>(it));
          return v;
        };

        // Default joint names consistent with project usage
        const std::vector<std::string> left_arm_joint_names = {
            "idx21_arm_l_joint1", "idx22_arm_l_joint2", "idx23_arm_l_joint3",
            "idx24_arm_l_joint4", "idx25_arm_l_joint5", "idx26_arm_l_joint6",
            "idx27_arm_l_joint7"};
        const std::vector<std::string> right_arm_joint_names = {
            "idx61_arm_r_joint1", "idx62_arm_r_joint2", "idx63_arm_r_joint3",
            "idx64_arm_r_joint4", "idx65_arm_r_joint5", "idx66_arm_r_joint6",
            "idx67_arm_r_joint7"};
        const std::vector<std::string> waist_joint_names = {
            "idx01_body_joint1", "idx02_body_joint2", "idx03_body_joint3",
            "idx04_body_joint4", "idx05_body_joint5"};
        const std::string left_ee_frame = "arm_l_end_link";
        const std::string right_ee_frame = "arm_r_end_link";
        const std::string base_frame_default =
            robot_link.empty() ? std::string("base_link") : robot_link;

        auto add_pose_target = [&](uint8_t group_id,
                                   const std::vector<double> &pose7,
                                   const std::string &target_frame) {
          if (pose7.size() != 7) {
            throw std::runtime_error(
                "ABS_POSE requires 7 elements [x,y,z,qx,qy,qz,qw]");
          }
          PlanningTarget t;
          t.group_id = group_id;
          t.target_type = static_cast<uint8_t>(PlanningTargetType::POSE);
          t.target_frame = target_frame;
          t.base_frame = base_frame_default;
          t.target_pose.position.x = pose7[0];
          t.target_pose.position.y = pose7[1];
          t.target_pose.position.z = pose7[2];
          t.target_pose.orientation.x = pose7[3];
          t.target_pose.orientation.y = pose7[4];
          t.target_pose.orientation.z = pose7[5];
          t.target_pose.orientation.w = pose7[6];
          req.targets.push_back(std::move(t));
        };

        auto add_joint_target = [&](uint8_t group_id,
                                    const std::vector<std::string> &names,
                                    const std::vector<double> &positions) {
          if (positions.size() != names.size()) {
            throw std::runtime_error(
                "ABS_JOINT size mismatch with default joint names");
          }
          PlanningTarget t;
          t.group_id = group_id;
          t.target_type = static_cast<uint8_t>(PlanningTargetType::JOINT);
          t.target_joint_names = names;
          t.target_joint_positions = positions;
          req.targets.push_back(std::move(t));
        };

        auto add_passive = [&](uint8_t group_id) {
          PlanningTarget t;
          t.group_id = group_id;
          t.target_type = static_cast<uint8_t>(PlanningTargetType::PASSIVE);
          req.targets.push_back(std::move(t));
        };

        if (robot_actions.size() == 0) {
          throw std::runtime_error(
              "robot_actions must contain at least one action dict");
        }
        auto action = py::cast<py::dict>(robot_actions[0]);

        auto handle_arm = [&](const char *key, uint8_t group_id,
                              const std::vector<std::string> &joint_names,
                              const std::string &ee_frame) {
          if (!action.contains(key))
            return;
          auto item = py::cast<py::dict>(action[key]);
          std::string ctype = item.contains("control_type")
                                  ? py::cast<std::string>(item["control_type"])
                                  : std::string();
          if (ctype.empty())
            return;
          if (ctype == "ABS_POSE") {
            if (!item.contains("action_data"))
              throw std::runtime_error("ABS_POSE requires action_data");
            add_pose_target(group_id == 2 ? 2 : 3,
                            to_vec(item["action_data"].cast<py::list>()),
                            ee_frame);
          } else if (ctype == "ABS_JOINT") {
            if (!item.contains("action_data"))
              throw std::runtime_error("ABS_JOINT requires action_data");
            add_joint_target(group_id, joint_names,
                             to_vec(item["action_data"].cast<py::list>()));
          } else if (ctype == "PASSIVE") {
            add_passive(group_id);
          } else {
            throw std::runtime_error(
                std::string("Unsupported control_type for arm: ") + ctype);
          }
        };

        auto handle_waist = [&]() {
          const char *key = "waist";
          if (!action.contains(key))
            return;
          auto item = py::cast<py::dict>(action[key]);
          std::string ctype = item.contains("control_type")
                                  ? py::cast<std::string>(item["control_type"])
                                  : std::string();
          if (ctype.empty())
            return;
          if (ctype == "ABS_JOINT") {
            if (!item.contains("action_data"))
              throw std::runtime_error("waist ABS_JOINT requires action_data");
            add_joint_target(static_cast<uint8_t>(PlanningGroup::WAIST_LIFT),
                             waist_joint_names,
                             to_vec(item["action_data"].cast<py::list>()));
          } else if (ctype == "PASSIVE") {
            add_passive(static_cast<uint8_t>(PlanningGroup::WAIST_LIFT));
          } else if (ctype == "ABS_POSE") {
            throw std::runtime_error(
                "waist ABS_POSE not supported in planner wrapper");
          }
        };

        auto handle_effector = [&](const char *key, uint8_t group_id,
                                   const std::string &default_joint_name) {
          if (!action.contains(key))
            return;
          auto item = py::cast<py::dict>(action[key]);
          std::string ctype = item.contains("control_type")
                                  ? py::cast<std::string>(item["control_type"])
                                  : std::string();
          if (ctype.empty())
            return;
          if (ctype == "ABS_JOINT") {
            if (!item.contains("action_data"))
              throw std::runtime_error(
                  "effector ABS_JOINT requires action_data");
            auto vals = to_vec(item["action_data"].cast<py::list>());
            if (vals.empty())
              throw std::runtime_error("effector action_data cannot be empty");
            PlanningTarget t;
            t.group_id = group_id;
            t.target_type = static_cast<uint8_t>(PlanningTargetType::JOINT);
            t.target_joint_names = {default_joint_name};
            t.target_joint_positions = {vals[0]};
            req.targets.push_back(std::move(t));
          } else if (ctype == "PASSIVE") {
            add_passive(group_id);
          } else {
            throw std::runtime_error(
                "effector only supports ABS_JOINT or PASSIVE");
          }
        };

        handle_arm("left_arm", static_cast<uint8_t>(PlanningGroup::LEFT_ARM),
                   left_arm_joint_names, left_ee_frame);
        handle_arm("right_arm", static_cast<uint8_t>(PlanningGroup::RIGHT_ARM),
                   right_arm_joint_names, right_ee_frame);
        handle_waist();
        handle_effector("left_effector",
                        static_cast<uint8_t>(PlanningGroup::LEFT_TOOL),
                        "left_gripper_joint1");
        handle_effector("right_effector",
                        static_cast<uint8_t>(PlanningGroup::RIGHT_TOOL),
                        "right_gripper_joint1");

        if (req.targets.empty()) {
          throw std::runtime_error(
              "No valid planning targets constructed from robot_actions");
        }

        auto res = self.MotionPlanRequest(req);
        if (res != agibot::gdk::GDKRes::kSuccess) {
          throw std::runtime_error("MotionPlanRequest failed");
        }
        return 0;
      },
      py::arg("robot_actions"),
      py::arg("robot_link") = std::string("base_link"),
      py::arg("move_type") = std::string("INTERP_JOINT_SPACE"),
      py::arg("trajectory_reference_time") = 0.5, py::arg("timeout") = 10.0,
      py::arg("enable_env_collision") = true,
      py::arg("enable_self_collision") = true,
      py::arg("enable_com_check") = false, py::arg("log_level") = 2);
  m.attr("Robot").cast<py::class_<agibot::gdk::Robot>>().def(
      "get_chassis_power_state", [](agibot::gdk::Robot &self) {
        agibot::gdk::ChassisPowerState chassis_power_state;
        auto res = self.GetChassisPowerState(chassis_power_state);
        if (res != agibot::gdk::GDKRes::kSuccess) {
          throw std::runtime_error("GetChassisPowerState failed");
        }
        return chassis_power_state;
      });
  m.attr("Robot").cast<py::class_<agibot::gdk::Robot>>().def(
      "get_chest_power_state", [](agibot::gdk::Robot &self) {
        agibot::gdk::ChestPowerState chest_power_state;
        auto res = self.GetChestPowerState(chest_power_state);
        if (res != agibot::gdk::GDKRes::kSuccess) {
          throw std::runtime_error("GetChestPowerState failed");
        }
        return chest_power_state;
      });
  m.attr("Robot").cast<py::class_<agibot::gdk::Robot>>().def(
      "set_reference_frame_poses", [](agibot::gdk::Robot &self,
                                     const double& l_reference_frame_orientation_x,
                                     const double& l_reference_frame_orientation_y,
                                     const double& l_reference_frame_orientation_z,
                                     const double& l_reference_frame_orientation_w,
                                     const double& r_reference_frame_orientation_x,
                                     const double& r_reference_frame_orientation_y,
                                     const double& r_reference_frame_orientation_z,
                                     const double& r_reference_frame_orientation_w) {
        auto res = self.SetReferenceFramePoses(l_reference_frame_orientation_x,
                                               l_reference_frame_orientation_y, 
                                               l_reference_frame_orientation_z, 
                                               l_reference_frame_orientation_w, 
                                               r_reference_frame_orientation_x, 
                                               r_reference_frame_orientation_y, 
                                               r_reference_frame_orientation_z, 
                                               r_reference_frame_orientation_w);
        if (res != agibot::gdk::GDKRes::kSuccess) {
          throw std::runtime_error("SetReferenceFramePoses failed");
        }
        return 0;
      });
  m.attr("Robot").cast<py::class_<agibot::gdk::Robot>>().def(
      "joint_servo_control",   [](agibot::gdk::Robot &self,
                                         const agibot::gdk::JointServoControlReq &joint_servo_control_req,
                                         bool enable_low_latency) {
        auto res = self.JointServoControl(joint_servo_control_req, enable_low_latency);
        if (res != agibot::gdk::GDKRes::kSuccess) {
          throw std::runtime_error("JointServoControl failed");
        }
        return 0;
      },
      py::arg("joint_servo_control_req"),
      py::arg("enable_low_latency") = false);

  m.attr("Robot").cast<py::class_<agibot::gdk::Robot>>().def(
      "move_head_joint_servo", [](agibot::gdk::Robot &self,
                                 py::list &positions,
                                 const double control_period,
                                 const bool enable_low_latency) {
                                  std::vector<double> head_positions;
        for (const auto &position : positions) {
          head_positions.push_back(position.cast<double>());
        }
        auto res = self.MoveHeadJointServo(head_positions, control_period, enable_low_latency);
        if (res == agibot::gdk::GDKRes::kSuccess) {
          return 0;
        } else {
          throw std::runtime_error("Failed to move head");
        }
      },
      py::arg("positions"),
      py::arg("control_period"),
      py::arg("enable_low_latency") = false);
  m.attr("Robot").cast<py::class_<agibot::gdk::Robot>>().def(
      "move_waist_joint_servo", [](agibot::gdk::Robot &self,
                                 py::list &positions,
                                 const double control_period,
                                 const bool enable_low_latency) {
        std::vector<double> waist_positions;
        for (const auto &position : positions) {
          waist_positions.push_back(position.cast<double>());
        }
        
        auto res = self.MoveWaistJointServo(waist_positions, control_period, enable_low_latency);
        if (res == agibot::gdk::GDKRes::kSuccess) {
          return 0;
        } else {
          throw std::runtime_error("Failed to move waist");
        }
      },
      py::arg("positions"),
      py::arg("control_period"),
      py::arg("enable_low_latency") = false);
  m.attr("Robot").cast<py::class_<agibot::gdk::Robot>>().def(
      "move_arm_joint_servo", [](agibot::gdk::Robot &self,
                                 py::list &positions,
                                 const double control_period,
                                 const int control_group,
                                 const bool enable_low_latency) {
        std::vector<double> arm_positions;
        for (const auto &position : positions) {
          arm_positions.push_back(position.cast<double>());
        }
        
        auto res = self.MoveArmJointServo(arm_positions, control_period, control_group, enable_low_latency);
        if (res == agibot::gdk::GDKRes::kSuccess) {
          return 0;
        } else {
          throw std::runtime_error("Failed to move arm");
        }
      },
      py::arg("positions"),
      py::arg("control_period"),
      py::arg("control_group"),
      py::arg("enable_low_latency") = false);
  m.attr("Robot").cast<py::class_<agibot::gdk::Robot>>().def(
      "servo_control_arm_pos", [](agibot::gdk::Robot &self,
                                 py::list &positions,
                                 const int control_group) {
        std::vector<double> arm_positions;
        for (const auto &position : positions) {
          arm_positions.push_back(position.cast<double>());
        }
        auto res = self.ServoControlArmPos(arm_positions, control_group);
      },
      py::arg("positions"),
      py::arg("control_group"));
}