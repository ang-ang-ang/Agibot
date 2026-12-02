#include <pybind11/numpy.h>
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "common/dds.h"
#include "common/types.h"
#include "gdk/gdk.h"

namespace py = pybind11;

void bind_types(py::module& m) {
  py::enum_<agibot::gdk::CameraType>(m, "CameraType")
      .value("kCameraUnknown", agibot::gdk::CameraType::kCameraUnknown)
      .value("kHeadBackFisheye", agibot::gdk::CameraType::kHeadBackFisheye)
      .value("kHeadLeftFisheye", agibot::gdk::CameraType::kHeadLeftFisheye)
      .value("kHeadRightFisheye", agibot::gdk::CameraType::kHeadRightFisheye)
      .value("kHeadStereoLeft", agibot::gdk::CameraType::kHeadStereoLeft)
      .value("kHeadStereoRight", agibot::gdk::CameraType::kHeadStereoRight)
      .value("kHandLeftColor", agibot::gdk::CameraType::kHandLeftColor)
      .value("kHandRightColor", agibot::gdk::CameraType::kHandRightColor)
      .value("kHeadColor", agibot::gdk::CameraType::kHeadColor)
      .value("kHeadDepth", agibot::gdk::CameraType::kHeadDepth)
      .value("kHandLeftDepth", agibot::gdk::CameraType::kHandLeftDepth)
      .value("kHandRightDepth", agibot::gdk::CameraType::kHandRightDepth)
      .value("kHandLeftUpperColor",
             agibot::gdk::CameraType::kHandLeftUpperColor)
      .value("kHandRightUpperColor",
             agibot::gdk::CameraType::kHandRightUpperColor)
      .value("kHandLeftLowerColor",
             agibot::gdk::CameraType::kHandLeftLowerColor)
      .value("kHandRightLowerColor",
             agibot::gdk::CameraType::kHandRightLowerColor)
      .value("kHandLeftUpperDepth",
             agibot::gdk::CameraType::kHandLeftUpperDepth)
      .value("kHandRightUpperDepth",
             agibot::gdk::CameraType::kHandRightUpperDepth)
      .value("kHandLeftLowerDepth",
             agibot::gdk::CameraType::kHandLeftLowerDepth)
      .value("kHandRightLowerDepth",
             agibot::gdk::CameraType::kHandRightLowerDepth)
      .export_values();
  py::enum_<agibot::gdk::LidarType>(m, "LidarType")
      .value("kLidarUnknown", agibot::gdk::LidarType::kLidarUnknown)
      .value("kLidarFront", agibot::gdk::LidarType::kLidarFront)
      .value("kLidarBack", agibot::gdk::LidarType::kLidarBack)
      .export_values();
  py::enum_<agibot::gdk::ImuType>(m, "ImuType")
      .value("kImuUnknown", agibot::gdk::ImuType::kImuUnknown)
      .value("kImuFront", agibot::gdk::ImuType::kImuFront)
      .value("kImuBack", agibot::gdk::ImuType::kImuBack)
      .value("kImuChassis", agibot::gdk::ImuType::kImuChassis)
      .export_values();

  py::enum_<agibot::gdk::GDKRes>(m, "GDKRes")
      .value("kSuccess", agibot::gdk::GDKRes::kSuccess)
      .value("kInvalidInput", agibot::gdk::GDKRes::kInvalidInput)
      .value("kInvalidOutput", agibot::gdk::GDKRes::kInvalidOutput)
      .value("kRuntimeError", agibot::gdk::GDKRes::kRuntimeError)
      .value("kUnknown", agibot::gdk::GDKRes::kUnknown)
      .export_values();

  py::enum_<agibot::gdk::EndEffectorControlGroup>(m, "EndEffectorControlGroup")
      .value("kUnknown", agibot::gdk::EndEffectorControlGroup::kUnknown)
      .value("kLeftArm", agibot::gdk::EndEffectorControlGroup::kLeftArm)
      .value("kRightArm", agibot::gdk::EndEffectorControlGroup::kRightArm)
      .value("kBothArms", agibot::gdk::EndEffectorControlGroup::kBothArms)
      .value("kLeftArmWaistLift",
             agibot::gdk::EndEffectorControlGroup::kLeftArmWaistLift)
      .value("kRightArmWaistLift",
             agibot::gdk::EndEffectorControlGroup::kRightArmWaistLift)
      .value("kBothArmsWaistLift",
             agibot::gdk::EndEffectorControlGroup::kBothArmsWaistLift)
      .value("kLeftArmWaistPitch",
             agibot::gdk::EndEffectorControlGroup::kLeftArmWaistPitch)
      .value("kRightArmWaistPitch",
             agibot::gdk::EndEffectorControlGroup::kRightArmWaistPitch)
      .value("kBothArmsWaistPitch",
             agibot::gdk::EndEffectorControlGroup::kBothArmsWaistPitch)
      .value("kLeftArmWaist",
             agibot::gdk::EndEffectorControlGroup::kLeftArmWaist)
      .value("kRightArmWaist",
             agibot::gdk::EndEffectorControlGroup::kRightArmWaist)
      .value("kBothArmsWaist",
             agibot::gdk::EndEffectorControlGroup::kBothArmsWaist)
      .export_values();

  py::class_<agibot::gdk::Vector3>(m, "Vector3")
      .def(py::init<>())
      .def_readwrite("x", &agibot::gdk::Vector3::x)
      .def_readwrite("y", &agibot::gdk::Vector3::y)
      .def_readwrite("z", &agibot::gdk::Vector3::z)
      .def("__repr__", [](const agibot::gdk::Vector3& self) {
        std::ostringstream oss;
        oss << "<Vector3 x=" << self.x << ", y=" << self.y << ", z=" << self.z
            << ">";
        return oss.str();
      });

  py::class_<agibot::gdk::Quaternion>(m, "Quaternion")
      .def(py::init<>())
      .def_readwrite("x", &agibot::gdk::Quaternion::x)
      .def_readwrite("y", &agibot::gdk::Quaternion::y)
      .def_readwrite("z", &agibot::gdk::Quaternion::z)
      .def_readwrite("w", &agibot::gdk::Quaternion::w)
      .def("__repr__", [](const agibot::gdk::Quaternion& self) {
        std::ostringstream oss;
        oss << "<Quaternion x=" << self.x << ", y=" << self.y
            << ", z=" << self.z << ", w=" << self.w << ">";
        return oss.str();
      });

  py::class_<agibot::gdk::Pose>(m, "Pose")
      .def(py::init<>())
      .def_readwrite("position", &agibot::gdk::Pose::position)
      .def_readwrite("orientation", &agibot::gdk::Pose::orientation)
      .def("__repr__", [](const agibot::gdk::Pose& self) {
        std::ostringstream oss;
        oss << "<Pose position=(" << self.position.x << "," << self.position.y
            << "," << self.position.z << ")"
            << ", orientation=(" << self.orientation.x << ","
            << self.orientation.y << "," << self.orientation.z << ","
            << self.orientation.w << ")>";
        return oss.str();
      });

  py::class_<agibot::gdk::Twist>(m, "Twist")
      .def(py::init<>())
      .def_readwrite("linear", &agibot::gdk::Twist::linear)
      .def_readwrite("angular", &agibot::gdk::Twist::angular)
      .def("__repr__", [](const agibot::gdk::Twist& self) {
        std::ostringstream oss;
        oss << "<Twist linear=(" << self.linear.x << "," << self.linear.y << ","
            << self.linear.z << ")"
            << ", angular=(" << self.angular.x << "," << self.angular.y << ","
            << self.angular.z << ")>";
        return oss.str();
      });

  py::class_<agibot::gdk::Wrench>(m, "Wrench")
      .def(py::init<>())
      .def_readwrite("force", &agibot::gdk::Wrench::force)
      .def_readwrite("torque", &agibot::gdk::Wrench::torque)
      .def("__repr__", [](const agibot::gdk::Wrench& self) {
        std::ostringstream oss;
        oss << "<Wrench force=(" << self.force.x << "," << self.force.y << ","
            << self.force.z << ")"
            << ", torque=(" << self.torque.x << "," << self.torque.y << ","
            << self.torque.z << ")>";
        return oss.str();
      });

  // 点云相关类型绑定
  py::class_<agibot::gdk::PointField>(m, "PointField")
      .def(py::init<>())
      .def_readwrite("name", &agibot::gdk::PointField::name)
      .def_readwrite("offset", &agibot::gdk::PointField::offset)
      .def_readwrite("datatype", &agibot::gdk::PointField::datatype)
      .def_readwrite("count", &agibot::gdk::PointField::count)
      .def("__repr__", [](const agibot::gdk::PointField& self) {
        std::ostringstream oss;
        oss << "<PointField name='" << self.name << "', offset=" << self.offset
            << ", datatype=" << int(self.datatype) << ", count=" << self.count
            << ">";
        return oss.str();
      });

  py::class_<agibot::gdk::PointCloud, std::shared_ptr<agibot::gdk::PointCloud>>(
      m, "PointCloud")
      .def(py::init<>())
      .def_readwrite("width", &agibot::gdk::PointCloud::width)
      .def_readwrite("height", &agibot::gdk::PointCloud::height)
      .def_readwrite("fields", &agibot::gdk::PointCloud::fields)
      .def_readwrite("point_step", &agibot::gdk::PointCloud::point_step)
      .def_readwrite("row_step", &agibot::gdk::PointCloud::row_step)
      .def_readwrite("is_bigendian", &agibot::gdk::PointCloud::is_bigendian)
      .def_readwrite("is_dense", &agibot::gdk::PointCloud::is_dense)
      .def_property_readonly(
          "data",
          [](const agibot::gdk::PointCloud& self) -> py::object {
            return py::array_t<uint8_t>(
                {static_cast<py::ssize_t>(self.data_view.size())},  // shape
                {sizeof(uint8_t)},                                  // stride
                self.data_view.data(),  // data pointer
                py::cast(self));        // keep PointCloud alive
          })
      .def_property_readonly("data_size",
                             [](const agibot::gdk::PointCloud& self) -> size_t {
                               return self.data_view.size();
                             })
      .def_readwrite("timestamp_ns", &agibot::gdk::PointCloud::timestamp_ns);

  // IMU类型绑定
  py::class_<agibot::gdk::ImuData, std::shared_ptr<agibot::gdk::ImuData>>(
      m, "ImuData")
      .def(py::init<>())
      .def_readwrite("angular_velocity",
                     &agibot::gdk::ImuData::angular_velocity)
      .def_readwrite("linear_acceleration",
                     &agibot::gdk::ImuData::linear_acceleration)
      .def_readwrite("timestamp_ns", &agibot::gdk::ImuData::timestamp_ns)
      .def("__repr__", [](const agibot::gdk::ImuData& self) {
        std::ostringstream oss;
        oss << "<ImuData angular_velocity=(" << self.angular_velocity.x << ","
            << self.angular_velocity.y << "," << self.angular_velocity.z << ")"
            << ", linear_acceleration=(" << self.linear_acceleration.x << ","
            << self.linear_acceleration.y << "," << self.linear_acceleration.z
            << ")"
            << ", timestamp_ns=" << self.timestamp_ns << ">";
        return oss.str();
      });

  // 关节状态类型绑定
  py::class_<agibot::gdk::JointState>(m, "JointState")
      .def(py::init<>())
      .def_readwrite("name", &agibot::gdk::JointState::name)
      .def_readwrite("mode", &agibot::gdk::JointState::mode)
      .def_readwrite("position", &agibot::gdk::JointState::position)
      .def_readwrite("velocity", &agibot::gdk::JointState::velocity)
      .def_readwrite("effort", &agibot::gdk::JointState::effort)
      .def_readwrite("motor_position", &agibot::gdk::JointState::motor_position)
      .def_readwrite("motor_velocity", &agibot::gdk::JointState::motor_velocity)
      .def_readwrite("motor_current", &agibot::gdk::JointState::motor_current)
      .def_readwrite("error_code", &agibot::gdk::JointState::error_code)
      .def("__repr__", [](const agibot::gdk::JointState& self) {
        std::ostringstream oss;
        oss << "<JointState name='" << self.name << "', mode=" << self.mode
            << ", position=" << self.position << ", velocity=" << self.velocity
            << ", effort=" << self.effort << ">";
        return oss.str();
      });

  py::class_<agibot::gdk::JointStates>(m, "JointStates")
      .def(py::init<>())
      .def_readwrite("nums", &agibot::gdk::JointStates::nums)
      .def_readwrite("group", &agibot::gdk::JointStates::group)
      .def_readwrite("target_type", &agibot::gdk::JointStates::target_type)
      .def_readwrite("states", &agibot::gdk::JointStates::states)
      .def_readwrite("timestamp", &agibot::gdk::JointStates::timestamp)
      .def("__repr__", [](const agibot::gdk::JointStates& self) {
        std::ostringstream oss;
        oss << "<JointStates nums=" << self.nums
            << ", states.size=" << self.states.size()
            << ", timestamp=" << self.timestamp << ">";
        return oss.str();
      });
  py::class_<agibot::gdk::JointServoControlReq>(m, "JointServoControlReq")
      .def(py::init<>())
      .def_readwrite("control_period", &agibot::gdk::JointServoControlReq::control_period)
      .def_readwrite("joint_names", &agibot::gdk::JointServoControlReq::joint_names)
      .def_readwrite("joint_positions", &agibot::gdk::JointServoControlReq::joint_positions)
      .def_readwrite("joint_velocities", &agibot::gdk::JointServoControlReq::joint_velocities)
      .def("__repr__", [](const agibot::gdk::JointServoControlReq& self) {
        std::ostringstream oss;
        oss << "<JointServoControlReq control_period=" << self.control_period
            << ", joint_names.size=" << self.joint_names.size()
            << ", joint_positions.size=" << self.joint_positions.size()
            << ", joint_velocities.size=" << self.joint_velocities.size()
            << ">";
        return oss.str();
      });

  py::class_<agibot::gdk::MotorState>(m, "MotorState")
      .def(py::init<>())
      .def_readwrite("id", &agibot::gdk::MotorState::id)
      .def_readwrite("enable", &agibot::gdk::MotorState::enable)
      .def_readwrite("position", &agibot::gdk::MotorState::position)
      .def_readwrite("velocity", &agibot::gdk::MotorState::velocity)
      .def_readwrite("effort", &agibot::gdk::MotorState::effort)
      .def_readwrite("current", &agibot::gdk::MotorState::current)
      .def_readwrite("voltage", &agibot::gdk::MotorState::voltage)
      .def_readwrite("temperature", &agibot::gdk::MotorState::temperature)
      .def_readwrite("status", &agibot::gdk::MotorState::status)
      .def_readwrite("err_code", &agibot::gdk::MotorState::err_code)
      .def("__repr__", [](const agibot::gdk::MotorState& self) {
        std::ostringstream oss;
        oss << "<MotorState id=" << self.id << ", enable=" << self.enable
            << ", position=" << self.position << ", velocity=" << self.velocity
            << ", effort=" << self.effort << ">";
        return oss.str();
      });

  py::class_<agibot::gdk::EndState>(m, "EndState")
      .def(py::init<>())
      .def_readwrite("controlled", &agibot::gdk::EndState::controlled)
      .def_readwrite("type", &agibot::gdk::EndState::type)
      .def_readwrite("names", &agibot::gdk::EndState::names)
      .def_readwrite("end_states", &agibot::gdk::EndState::end_states)
      .def("__repr__", [](const agibot::gdk::EndState& self) {
        std::ostringstream oss;
        oss << "<EndState controlled=" << self.controlled
            << ", type=" << self.type << ", names.size=" << self.names.size()
            << ", end_states.size=" << self.end_states.size() << ">";
        return oss.str();
      });

  py::class_<agibot::gdk::DualEndState>(m, "DualEndState")
      .def(py::init<>())
      .def_readwrite("left_end_state",
                     &agibot::gdk::DualEndState::left_end_state)
      .def_readwrite("right_end_state",
                     &agibot::gdk::DualEndState::right_end_state)
      .def("__repr__", [](const agibot::gdk::DualEndState& self) {
        std::ostringstream oss;
        oss << "<DualEndState left_end_state=(controlled="
            << self.left_end_state.controlled
            << ", type=" << self.left_end_state.type
            << ", names.size=" << self.left_end_state.names.size()
            << ", end_states.size=" << self.left_end_state.end_states.size()
            << "), right_end_state=(controlled="
            << self.right_end_state.controlled
            << ", type=" << self.right_end_state.type
            << ", names.size=" << self.right_end_state.names.size()
            << ", end_states.size=" << self.right_end_state.end_states.size()
            << ")>";
        return oss.str();
      });

  py::class_<agibot::gdk::WholeBodyStatus>(m, "WholeBodyStatus")
      .def(py::init<>())
      .def_readwrite("right_arm_error",
                     &agibot::gdk::WholeBodyStatus::right_arm_error)
      .def_readwrite("left_arm_error",
                     &agibot::gdk::WholeBodyStatus::left_arm_error)
      .def_readwrite("right_arm_control",
                     &agibot::gdk::WholeBodyStatus::right_arm_control)
      .def_readwrite("left_arm_control",
                     &agibot::gdk::WholeBodyStatus::left_arm_control)
      .def_readwrite("right_arm_estop",
                     &agibot::gdk::WholeBodyStatus::right_arm_estop)
      .def_readwrite("left_arm_estop",
                     &agibot::gdk::WholeBodyStatus::left_arm_estop)
      .def_readwrite("right_end_error",
                     &agibot::gdk::WholeBodyStatus::right_end_error)
      .def_readwrite("left_end_error",
                     &agibot::gdk::WholeBodyStatus::left_end_error)
      .def_readwrite("right_end_model",
                     &agibot::gdk::WholeBodyStatus::right_end_model)
      .def_readwrite("left_end_model",
                     &agibot::gdk::WholeBodyStatus::left_end_model)
      .def_readwrite("waist_error", &agibot::gdk::WholeBodyStatus::waist_error)
      .def_readwrite("lift_error", &agibot::gdk::WholeBodyStatus::lift_error)
      .def_readwrite("neck_error", &agibot::gdk::WholeBodyStatus::neck_error)
      .def_readwrite("chassis_error",
                     &agibot::gdk::WholeBodyStatus::chassis_error)
      .def_readwrite("timestamp", &agibot::gdk::WholeBodyStatus::timestamp)
      .def("__repr__", [](const agibot::gdk::WholeBodyStatus& self) {
        std::ostringstream oss;
        oss << "<WholeBodyStatus right_arm_error=" << self.right_arm_error
            << ", left_arm_error=" << self.left_arm_error
            << ", right_arm_control=" << self.right_arm_control
            << ", left_arm_control=" << self.left_arm_control
            << ", right_end_model='" << self.right_end_model << "'"
            << ", left_end_model='" << self.left_end_model << "'"
            << ", waist_error=" << self.waist_error
            << ", lift_error=" << self.lift_error
            << ", neck_error=" << self.neck_error
            << ", chassis_error=" << self.chassis_error
            << ", timestamp=" << self.timestamp << ">";
        return oss.str();
      });

  // 运动控制状态类型绑定
  py::class_<agibot::gdk::MotionControlStatus>(m, "MotionControlStatus")
      .def(py::init<>())
      .def_readwrite("frame_names",
                     &agibot::gdk::MotionControlStatus::frame_names)
      .def_readwrite("frame_poses",
                     &agibot::gdk::MotionControlStatus::frame_poses)
      .def_readwrite("collision_pairs_1",
                     &agibot::gdk::MotionControlStatus::collision_pairs_1)
      .def_readwrite("collision_pairs_2",
                     &agibot::gdk::MotionControlStatus::collision_pairs_2)
      .def_readwrite("mode", &agibot::gdk::MotionControlStatus::mode)
      .def_readwrite("error_code",
                     &agibot::gdk::MotionControlStatus::error_code)
      .def_readwrite("error_msg", &agibot::gdk::MotionControlStatus::error_msg)
      .def_readwrite("twists", &agibot::gdk::MotionControlStatus::twists)
      .def_readwrite("wrenches", &agibot::gdk::MotionControlStatus::wrenches)
      .def("__repr__", [](const agibot::gdk::MotionControlStatus& self) {
        std::ostringstream oss;
        oss << "<MotionControlStatus frame_names.size="
            << self.frame_names.size()
            << ", frame_poses.size=" << self.frame_poses.size()
            << ", collision_pairs_1.size=" << self.collision_pairs_1.size()
            << ", collision_pairs_2.size=" << self.collision_pairs_2.size()
            << ", mode=" << int(self.mode)
            << ", error_code=" << int(self.error_code) << ", error_msg='"
            << self.error_msg << "'"
            << ", twists.size=" << self.twists.size()
            << ", wrenches.size=" << self.wrenches.size() << ">";
        return oss.str();
      });

  py::class_<agibot::gdk::EndEffectorPose>(m, "EndEffectorPose")
      .def(py::init<>())
      .def_readwrite("life_time", &agibot::gdk::EndEffectorPose::life_time)
      .def_readwrite("group", &agibot::gdk::EndEffectorPose::group)
      .def_readwrite("left_end_effector_pose",
                     &agibot::gdk::EndEffectorPose::left_end_effector_pose)
      .def_readwrite("right_end_effector_pose",
                     &agibot::gdk::EndEffectorPose::right_end_effector_pose)
      .def("__repr__", [](const agibot::gdk::EndEffectorPose& self) {
        std::ostringstream oss;
        oss << "<EndEffectorPose group=" << self.group
            << ", left_end_effector_pose=("
            << self.left_end_effector_pose.position.x << ","
            << self.left_end_effector_pose.position.y << ","
            << self.left_end_effector_pose.position.z << ")"
            << ", right_end_effector_pose=("
            << self.right_end_effector_pose.position.x << ","
            << self.right_end_effector_pose.position.y << ","
            << self.right_end_effector_pose.position.z << ")"
            << ", life_time=" << self.life_time << ">";
        return oss.str();
      });

  py::class_<agibot::gdk::JointControlReq>(m, "JointControlReq")
      .def(py::init<>())
      .def_readwrite("detail", &agibot::gdk::JointControlReq::detail)
      .def_readwrite("life_time", &agibot::gdk::JointControlReq::life_time)
      .def_readwrite("joint_names", &agibot::gdk::JointControlReq::joint_names)
      .def_readwrite("joint_positions",
                     &agibot::gdk::JointControlReq::joint_positions)
      .def_readwrite("joint_velocities",
                     &agibot::gdk::JointControlReq::joint_velocities)
      .def("__repr__", [](const agibot::gdk::JointControlReq& self) {
        std::ostringstream oss;
        oss << "', joint_names.size=" << self.joint_names.size()
            << ", joint_positions.size=" << self.joint_positions.size()
            << ", joint_velocities.size=" << self.joint_velocities.size()
            << ", life_time=" << self.life_time << ", detail='" << self.detail
            << "'";
        oss << ">";
        return oss.str();
      });

  // MotionControlMode 枚举绑定
  py::enum_<agibot::gdk::MotionControlMode::InputSource>(m, "InputSource")
      .value("INPUT_AUTO",
             agibot::gdk::MotionControlMode::InputSource::INPUT_AUTO)
      .value("INPUT_TELEOP",
             agibot::gdk::MotionControlMode::InputSource::INPUT_TELEOP)
      .value("INPUT_HMI",
             agibot::gdk::MotionControlMode::InputSource::INPUT_HMI)
      .value("INPUT_END_BTN",
             agibot::gdk::MotionControlMode::InputSource::INPUT_END_BTN)
      .value("INPUT_VLA",
             agibot::gdk::MotionControlMode::InputSource::INPUT_VLA)
      .value("INPUT_RL", agibot::gdk::MotionControlMode::InputSource::INPUT_RL)
      .value("INPUT_GDK",
             agibot::gdk::MotionControlMode::InputSource::INPUT_GDK)
      .export_values();

  py::enum_<agibot::gdk::MotionControlMode::Target>(m, "Target")
      .value("TARGET_ARMS", agibot::gdk::MotionControlMode::Target::TARGET_ARMS)
      .value("TARGET_LEFT_ARM",
             agibot::gdk::MotionControlMode::Target::TARGET_LEFT_ARM)
      .value("TARGET_RIGHT_ARM",
             agibot::gdk::MotionControlMode::Target::TARGET_RIGHT_ARM)
      .export_values();

  py::enum_<agibot::gdk::MotionControlMode::ControlMode>(m, "ControlMode")
      .value("CTRL_AUTO_POS",
             agibot::gdk::MotionControlMode::ControlMode::CTRL_AUTO_POS)
      .value("CTRL_JOINT_POSITION",
             agibot::gdk::MotionControlMode::ControlMode::CTRL_JOINT_POSITION)
      .value(
          "CTRL_CARTESIAN_IMPEDANCE",
          agibot::gdk::MotionControlMode::ControlMode::CTRL_CARTESIAN_IMPEDANCE)
      .value("CTRL_JOINT_IMPEDANCE",
             agibot::gdk::MotionControlMode::ControlMode::CTRL_JOINT_IMPEDANCE)
      .value(
          "CTRL_GRAVITY_COMP_TEACH",
          agibot::gdk::MotionControlMode::ControlMode::CTRL_GRAVITY_COMP_TEACH)
      .export_values();

  py::enum_<agibot::gdk::MotionControlMode::SafeMode>(m, "SafeMode")
      .value("SAFE_NORMAL",
             agibot::gdk::MotionControlMode::SafeMode::SAFE_NORMAL)
      .value("SAFE_REDUCED",
             agibot::gdk::MotionControlMode::SafeMode::SAFE_REDUCED)
      .value("SAFE_STOP", agibot::gdk::MotionControlMode::SafeMode::SAFE_STOP)
      .export_values();

  // MotionControlMode 类绑定
  py::class_<agibot::gdk::MotionControlMode>(m, "MotionControlMode")
      .def(py::init<>())
      .def_readwrite("input_source",
                     &agibot::gdk::MotionControlMode::input_source)
      .def_readwrite("target", &agibot::gdk::MotionControlMode::target)
      .def_readwrite("control_mode",
                     &agibot::gdk::MotionControlMode::control_mode)
      .def_readwrite("safe_mode", &agibot::gdk::MotionControlMode::safe_mode)
      .def_readwrite("priority", &agibot::gdk::MotionControlMode::priority)
      .def("__repr__", [](const agibot::gdk::MotionControlMode& self) {
        std::ostringstream oss;
        oss << "<MotionControlMode input_source="
            << static_cast<int>(self.input_source)
            << ", target=" << static_cast<int>(self.target)
            << ", control_mode=" << static_cast<int>(self.control_mode)
            << ", safe_mode=" << static_cast<int>(self.safe_mode)
            << ", priority=" << static_cast<int>(self.priority) << ">";
        return oss.str();
      });

  // LoadInfo 类绑定
  py::class_<agibot::gdk::LoadInfo>(m, "LoadInfo")
      .def(py::init<>())
      .def_readwrite("mass", &agibot::gdk::LoadInfo::mass)
      .def_readwrite("f_x_center_load", &agibot::gdk::LoadInfo::f_x_center_load)
      .def_readwrite("load_inertia", &agibot::gdk::LoadInfo::load_inertia)
      .def("__repr__", [](const agibot::gdk::LoadInfo& self) {
        std::ostringstream oss;
        oss << "<LoadInfo mass=" << self.mass
            << ", f_x_center_load.size=" << self.f_x_center_load.size()
            << ", load_inertia.size=" << self.load_inertia.size();
        return oss.str();
      });

  py::enum_<agibot::gdk::Image::Encoding>(m, "Encoding")
      .value("UNCOMPRESSED", agibot::gdk::Image::Encoding::UNCOMPRESSED)
      .value("JPEG", agibot::gdk::Image::Encoding::JPEG)
      .value("PNG", agibot::gdk::Image::Encoding::PNG)
      .export_values();

  py::enum_<agibot::gdk::Image::ColorFormat>(m, "ColorFormat")
      .value("RGB", agibot::gdk::Image::ColorFormat::RGB)
      .value("BGR", agibot::gdk::Image::ColorFormat::BGR)
      .value("RGBA", agibot::gdk::Image::ColorFormat::RGBA)
      .value("BGRA", agibot::gdk::Image::ColorFormat::BGRA)
      .value("YUV420", agibot::gdk::Image::ColorFormat::YUV420)
      .value("YUV422", agibot::gdk::Image::ColorFormat::YUV422)
      .value("YUV444", agibot::gdk::Image::ColorFormat::YUV444)
      .value("NV12", agibot::gdk::Image::ColorFormat::NV12)
      .value("NV21", agibot::gdk::Image::ColorFormat::NV21)
      .value("GRAY8", agibot::gdk::Image::ColorFormat::GRAY8)
      .value("GRAY16", agibot::gdk::Image::ColorFormat::GRAY16)
      .value("BAYER_RGGB", agibot::gdk::Image::ColorFormat::BAYER_RGGB)
      .value("BAYER_BGGR", agibot::gdk::Image::ColorFormat::BAYER_BGGR)
      .value("BAYER_GBRG", agibot::gdk::Image::ColorFormat::BAYER_GBRG)
      .value("BAYER_GRBG", agibot::gdk::Image::ColorFormat::BAYER_GRBG)
      .value("RS2_FORMAT_Z16", agibot::gdk::Image::ColorFormat::RS2_FORMAT_Z16)
      .export_values();

  py::class_<agibot::gdk::LatencyStats>(m, "LatencyStats")
      .def(py::init<>())
      .def_property_readonly(
          "max_latency_ms",
          [](const agibot::gdk::LatencyStats& self) -> double {
            return self.max_latency_ms;
          })
      .def_property_readonly(
          "avg_latency_ms",
          [](const agibot::gdk::LatencyStats& self) -> double {
            return self.avg_latency_ms;
          })
      .def_property_readonly(
          "p99_latency_ms",
          [](const agibot::gdk::LatencyStats& self) -> double {
            return self.p99_latency_ms;
          })
      .def_property_readonly(
          "p999_latency_ms",
          [](const agibot::gdk::LatencyStats& self) -> double {
            return self.p999_latency_ms;
          })
      .def_property_readonly(
          "p9999_latency_ms",
          [](const agibot::gdk::LatencyStats& self) -> double {
            return self.p9999_latency_ms;
          })
      .def("__repr__", [](const agibot::gdk::LatencyStats& self) {
        std::ostringstream oss;
        oss << "<LatencyStats max=" << self.max_latency_ms
            << ", avg=" << self.avg_latency_ms
            << ", p99=" << self.p99_latency_ms
            << ", p999=" << self.p999_latency_ms
            << ", p9999=" << self.p9999_latency_ms << ">";
        return oss.str();
      });

  py::class_<agibot::gdk::UltrasonicRadarData>(m, "UltrasonicRadarData")
      .def(py::init<>())
      .def_readwrite("distance_mm",
                     &agibot::gdk::UltrasonicRadarData::distance_mm)
      .def_readwrite("fault_state",
                     &agibot::gdk::UltrasonicRadarData::fault_state)
      .def("__repr__", [](const agibot::gdk::UltrasonicRadarData& self) {
        std::ostringstream oss;
        oss << "<UltrasonicRadarData distance_mm=" << self.distance_mm
            << ", fault_state=" << self.fault_state << ">";
        return oss.str();
      });

  py::class_<agibot::gdk::UltrasonicRadars>(m, "UltrasonicRadars")
      .def(py::init<>())
      .def_readwrite("timestamp_ns",
                     &agibot::gdk::UltrasonicRadars::timestamp_ns)
      .def_readwrite("ultrasonic_radar_datas",
                     &agibot::gdk::UltrasonicRadars::ultrasonic_radar_datas)
      .def("__repr__", [](const agibot::gdk::UltrasonicRadars& self) {
        std::ostringstream oss;
        oss << "<UltrasonicRadars timestamp_ns=" << self.timestamp_ns
            << ", ultrasonic_radar_datas.size="
            << self.ultrasonic_radar_datas.size() << ">";
        return oss.str();
      });

  py::class_<agibot::gdk::Image, std::shared_ptr<agibot::gdk::Image>>(m,
                                                                      "Image")
      .def(py::init())
      .def_property_readonly(
          "data",
          [](const agibot::gdk::Image& self) -> py::object {
            return py::array_t<uint8_t>(
                {static_cast<py::ssize_t>(self.data_view.size())},  // shape
                {sizeof(uint8_t)},                                  // stride
                self.data_view.data(),  // data pointer
                py::cast(self));        // keep CosineDataPacket alive
          })
      .def_property_readonly("size",
                             [](const agibot::gdk::Image& self) -> size_t {
                               return self.data_view.size();
                             })
      .def_property_readonly(
          "width",
          [](const agibot::gdk::Image& self) -> int { return self.width; })
      .def_property_readonly(
          "height",
          [](const agibot::gdk::Image& self) -> int { return self.height; })
      .def_property_readonly("timestamp_ns",
                             [](const agibot::gdk::Image& self) -> uint64_t {
                               return self.timestamp_ns;
                             })
      .def_property_readonly(
          "encoding",
          [](const agibot::gdk::Image& self) -> agibot::gdk::Image::Encoding {
            return self.encoding;
          })
      .def_property_readonly(
          "color_format",
          [](const agibot::gdk::Image& self)
              -> agibot::gdk::Image::ColorFormat { return self.color_format; })
      .def_readwrite("bit_depth", &agibot::gdk::Image::bit_depth)
      .def("__repr__", [](const agibot::gdk::Image& self) {
        std::ostringstream oss;
        oss << "<Image width=" << self.width << ", height=" << self.height
            << ", bit_depth=" << int(self.bit_depth)
            << ", encoding=" << int(self.encoding)
            << ", color_format=" << int(self.color_format)
            << ", data_size=" << self.data_view.size()
            << ", timestamp_ns=" << self.timestamp_ns << ">";
        return oss.str();
      });

  py::class_<agibot::gdk::OccupancyGrid>(m, "OccupancyGrid")
      .def(py::init<>())
      .def_readwrite("width", &agibot::gdk::OccupancyGrid::width)
      .def_readwrite("height", &agibot::gdk::OccupancyGrid::height)
      .def_readwrite("resolution", &agibot::gdk::OccupancyGrid::resolution)
      .def_readwrite("origin", &agibot::gdk::OccupancyGrid::origin)
      .def_readwrite("data", &agibot::gdk::OccupancyGrid::data)
      .def_readwrite("timestamp_ns", &agibot::gdk::OccupancyGrid::timestamp_ns)
      .def("__repr__", [](const agibot::gdk::OccupancyGrid& self) {
        std::ostringstream oss;
        oss << "<OccupancyGrid width=" << self.width
            << ", height=" << self.height << ", resolution=" << self.resolution
            << ", data.size=" << self.data.size()
            << ", timestamp_ns=" << self.timestamp_ns << ">";
        return oss.str();
      });

  py::class_<agibot::gdk::GuidePtInfo>(m, "GuidePtInfo")
      .def(py::init<>())
      .def_readwrite("id", &agibot::gdk::GuidePtInfo::id)
      .def_readwrite("pt", &agibot::gdk::GuidePtInfo::pt)
      .def_readwrite("type", &agibot::gdk::GuidePtInfo::type)
      .def_readwrite("timestamp_ns", &agibot::gdk::GuidePtInfo::timestamp_ns)
      .def("__repr__", [](const agibot::gdk::GuidePtInfo& self) {
        std::ostringstream oss;
        oss << "<GuidePtInfo id=" << self.id << ", type=" << self.type
            << ", pt=(" << self.pt.position.x << "," << self.pt.position.y
            << "," << self.pt.position.z << ")"
            << ", timestamp_ns=" << self.timestamp_ns << ">";
        return oss.str();
      });

  py::class_<agibot::gdk::MapInfo>(m, "MapInfo")
      .def(py::init<>())
      .def_readwrite("gravity", &agibot::gdk::MapInfo::gravity)
      .def_readwrite("ground_cloud", &agibot::gdk::MapInfo::ground_cloud)
      .def_readwrite("nonground_cloud", &agibot::gdk::MapInfo::nonground_cloud)
      .def_readwrite("grid_map", &agibot::gdk::MapInfo::grid_map)
      .def_readwrite("walls", &agibot::gdk::MapInfo::walls)
      .def_readwrite("infeasible_areas",
                     &agibot::gdk::MapInfo::infeasible_areas)
      .def_readwrite("guide_pts", &agibot::gdk::MapInfo::guide_pts)
      .def_readwrite("status", &agibot::gdk::MapInfo::status)
      .def_readwrite("name", &agibot::gdk::MapInfo::name)
      .def_readwrite("id", &agibot::gdk::MapInfo::id)
      .def_readwrite("counter", &agibot::gdk::MapInfo::counter)
      .def_readwrite("timestamp_ns", &agibot::gdk::MapInfo::timestamp_ns)
      .def("__repr__", [](const agibot::gdk::MapInfo& self) {
        std::ostringstream oss;
        oss << "<MapInfo name='" << self.name << "', id=" << self.id
            << ", status=" << self.status << ", counter=" << self.counter
            << ", timestamp_ns=" << self.timestamp_ns
            << ", gravity=" << self.gravity.x << "," << self.gravity.y << ","
            << self.gravity.z << ", walls.size=" << self.walls.size()
            << ", infeasible_areas.size=" << self.infeasible_areas.size()
            << ", guide_pts.size=" << self.guide_pts.size() << ">";
        return oss.str();
      });

  // Motion Planning enums and types
  py::enum_<agibot::gdk::PlanningTargetType>(m, "PlanningTargetType")
      .value("POSE", agibot::gdk::PlanningTargetType::POSE)
      .value("JOINT", agibot::gdk::PlanningTargetType::JOINT)
      .value("PASSIVE", agibot::gdk::PlanningTargetType::PASSIVE)
      .export_values();

  py::enum_<agibot::gdk::PlanningGroup>(m, "PlanningGroup")
      .value("HEAD_YAW", agibot::gdk::PlanningGroup::HEAD_YAW)
      .value("HEAD_PITCH", agibot::gdk::PlanningGroup::HEAD_PITCH)
      .value("LEFT_ARM", agibot::gdk::PlanningGroup::LEFT_ARM)
      .value("RIGHT_ARM", agibot::gdk::PlanningGroup::RIGHT_ARM)
      .value("LEFT_TOOL", agibot::gdk::PlanningGroup::LEFT_TOOL)
      .value("RIGHT_TOOL", agibot::gdk::PlanningGroup::RIGHT_TOOL)
      .value("WAIST_LIFT", agibot::gdk::PlanningGroup::WAIST_LIFT)
      .value("WAIST_PITCH", agibot::gdk::PlanningGroup::WAIST_PITCH)
      .value("CHASSIS", agibot::gdk::PlanningGroup::CHASSIS)
      .value("HEAD_ROLL", agibot::gdk::PlanningGroup::HEAD_ROLL)
      .value("WAIST", agibot::gdk::PlanningGroup::WAIST)
      .export_values();

  py::enum_<agibot::gdk::MotionPlanType>(m, "MotionPlanType")
      .value("PLAN_JOINT_SPACE", agibot::gdk::MotionPlanType::PLAN_JOINT_SPACE)
      .value("PLAN_CARTESIAN_SPACE",
             agibot::gdk::MotionPlanType::PLAN_CARTESIAN_SPACE)
      .value("INTERP_JOINT_SPACE",
             agibot::gdk::MotionPlanType::INTERP_JOINT_SPACE)
      .value("INTERP_CARTESIAN_SPACE",
             agibot::gdk::MotionPlanType::INTERP_CARTESIAN_SPACE)
      .export_values();

  py::enum_<agibot::gdk::TimeParam>(m, "TimeParam")
      .value("SCALED_TIME", agibot::gdk::TimeParam::SCALED_TIME)
      .value("ACCURATE_TIME", agibot::gdk::TimeParam::ACCURATE_TIME)
      .export_values();

  py::enum_<agibot::gdk::PlanInputType>(m, "PlanInputType")
      .value("INPUT_VR", agibot::gdk::PlanInputType::INPUT_VR)
      .value("INPUT_MOCAP", agibot::gdk::PlanInputType::INPUT_MOCAP)
      .value("INPUT_HMI", agibot::gdk::PlanInputType::INPUT_HMI)
      .value("INPUT_GDK", agibot::gdk::PlanInputType::INPUT_GDK)
      .export_values();

  py::enum_<agibot::gdk::PlanLogLevel>(m, "PlanLogLevel")
      .value("VERBOSE", agibot::gdk::PlanLogLevel::VERBOSE)
      .value("DEBUG", agibot::gdk::PlanLogLevel::DEBUG)
      .value("RELEASE", agibot::gdk::PlanLogLevel::RELEASE)
      .value("NONE", agibot::gdk::PlanLogLevel::NONE)
      .export_values();

  py::class_<agibot::gdk::PlanningTarget>(m, "PlanningTarget")
      .def(py::init<>())
      .def_readwrite("group_id", &agibot::gdk::PlanningTarget::group_id)
      .def_readwrite("target_type", &agibot::gdk::PlanningTarget::target_type)
      .def_readwrite("target_frame", &agibot::gdk::PlanningTarget::target_frame)
      .def_readwrite("base_frame", &agibot::gdk::PlanningTarget::base_frame)
      .def_readwrite("target_pose", &agibot::gdk::PlanningTarget::target_pose)
      .def_readwrite("target_velocity",
                     &agibot::gdk::PlanningTarget::target_velocity)
      .def_readwrite("target_joint_names",
                     &agibot::gdk::PlanningTarget::target_joint_names)
      .def_readwrite("target_joint_positions",
                     &agibot::gdk::PlanningTarget::target_joint_positions)
      .def_readwrite("target_joint_velocity",
                     &agibot::gdk::PlanningTarget::target_joint_velocity)
      .def("__repr__", [](const agibot::gdk::PlanningTarget& self) {
        std::ostringstream oss;
        oss << "<PlanningTarget group_id=" << int(self.group_id)
            << ", target_type=" << int(self.target_type) << ", target_frame='"
            << self.target_frame << "'"
            << ", base_frame='" << self.base_frame << "'"
            << ">";
        return oss.str();
      });

  py::class_<agibot::gdk::MotionPlanReq>(m, "MotionPlanReq")
      .def(py::init<>())
      .def_readwrite("input_type", &agibot::gdk::MotionPlanReq::input_type)
      .def_readwrite("type", &agibot::gdk::MotionPlanReq::type)
      .def_readwrite("targets", &agibot::gdk::MotionPlanReq::targets)
      .def_readwrite("time_parametization",
                     &agibot::gdk::MotionPlanReq::time_parametization)
      .def_readwrite("time", &agibot::gdk::MotionPlanReq::time)
      .def_readwrite("timeout", &agibot::gdk::MotionPlanReq::timeout)
      .def_readwrite("seed", &agibot::gdk::MotionPlanReq::seed)
      .def_readwrite("root_log_path",
                     &agibot::gdk::MotionPlanReq::root_log_path)
      .def_readwrite("log_level", &agibot::gdk::MotionPlanReq::log_level)
      .def_readwrite("enable_env_collision",
                     &agibot::gdk::MotionPlanReq::enable_env_collision)
      .def_readwrite("enable_self_collision",
                     &agibot::gdk::MotionPlanReq::enable_self_collision)
      .def_readwrite("enable_com_check",
                     &agibot::gdk::MotionPlanReq::enable_com_check)
      .def_readwrite("uuid", &agibot::gdk::MotionPlanReq::uuid)
      .def("__repr__", [](const agibot::gdk::MotionPlanReq& self) {
        std::ostringstream oss;
        oss << "<MotionPlanReq type=" << int(self.type)
            << ", targets.size=" << self.targets.size()
            << ", time=" << self.time << ", timeout=" << self.timeout << ">";
        return oss.str();
      });

  py::class_<agibot::gdk::UpdateMapInfo>(m, "UpdateMapInfo")
      .def(py::init<>())
      .def_readwrite("id", &agibot::gdk::UpdateMapInfo::id)
      .def_readwrite("name", &agibot::gdk::UpdateMapInfo::name)
      .def_readwrite("remove_areas", &agibot::gdk::UpdateMapInfo::remove_areas)
      .def_readwrite("walls", &agibot::gdk::UpdateMapInfo::walls)
      .def_readwrite("infeasible_areas",
                     &agibot::gdk::UpdateMapInfo::infeasible_areas)
      .def_readwrite("guide_pts", &agibot::gdk::UpdateMapInfo::guide_pts)
      .def_readwrite("counter", &agibot::gdk::UpdateMapInfo::counter)
      .def("__repr__", [](const agibot::gdk::UpdateMapInfo& self) {
        std::ostringstream oss;
        oss << "<UpdateMapInfo id=" << self.id << ", name='" << self.name << "'"
            << ", remove_areas.size=" << self.remove_areas.size()
            << ", walls.size=" << self.walls.size()
            << ", infeasible_areas.size=" << self.infeasible_areas.size()
            << ", guide_pts.size=" << self.guide_pts.size()
            << ", counter=" << self.counter << ">";
        return oss.str();
      });

  py::class_<agibot::gdk::MapName>(m, "MapName")
      .def(py::init<>())
      .def_readwrite("id", &agibot::gdk::MapName::id)
      .def_readwrite("name", &agibot::gdk::MapName::name)
      .def_readwrite("is_curr_map", &agibot::gdk::MapName::is_curr_map)
      .def("__repr__", [](const agibot::gdk::MapName& self) {
        std::ostringstream oss;
        oss << "<MapName id=" << self.id << ", name='" << self.name << "'"
            << ", is_curr_map=" << self.is_curr_map << ">";
        return oss.str();
      });

  py::class_<agibot::gdk::NaviReq>(m, "NaviReq")
      .def(py::init<>())
      .def_readwrite("target", &agibot::gdk::NaviReq::target)
      .def_readwrite("timestamp_ns", &agibot::gdk::NaviReq::timestamp_ns)
      .def("__repr__", [](const agibot::gdk::NaviReq& self) {
        std::ostringstream oss;
        oss << "<NaviReq target=(" << self.target.position.x << ","
            << self.target.position.y << "," << self.target.position.z << ")"
            << ", timestamp_ns=" << self.timestamp_ns << ">";
        return oss.str();
      });

  py::class_<agibot::gdk::PNCTaskState>(m, "PNCTaskState")
      .def(py::init<>())
      .def_readwrite("id", &agibot::gdk::PNCTaskState::id)
      .def_readwrite("state", &agibot::gdk::PNCTaskState::state)
      .def_readwrite("type", &agibot::gdk::PNCTaskState::type)
      .def_readwrite("message", &agibot::gdk::PNCTaskState::message)
      .def("__repr__", [](const agibot::gdk::PNCTaskState& self) {
        std::ostringstream oss;
        oss << "<PNCTaskState id=" << self.id << ", state=" << self.state
            << ", type=" << self.type << ", message='" << self.message << "'>";
        return oss.str();
      });

  py::class_<agibot::gdk::PoseWithCovariance>(m, "PoseWithCovariance")
      .def(py::init<>())
      .def_readwrite("pose", &agibot::gdk::PoseWithCovariance::pose)
      .def_readwrite("covariance", &agibot::gdk::PoseWithCovariance::covariance)
      .def("__repr__", [](const agibot::gdk::PoseWithCovariance& self) {
        std::ostringstream oss;
        oss << "<PoseWithCovariance pose=(" << self.pose.position.x << ","
            << self.pose.position.y << "," << self.pose.position.z << ")"
            << ", covariance.size=" << self.covariance.size() << ">";
        return oss.str();
      });

  py::class_<agibot::gdk::TwistWithCovariance>(m, "TwistWithCovariance")
      .def(py::init<>())
      .def_readwrite("twist", &agibot::gdk::TwistWithCovariance::twist)
      .def_readwrite("covariance",
                     &agibot::gdk::TwistWithCovariance::covariance)
      .def("__repr__", [](const agibot::gdk::TwistWithCovariance& self) {
        std::ostringstream oss;
        oss << "<TwistWithCovariance twist.linear=(" << self.twist.linear.x
            << "," << self.twist.linear.y << "," << self.twist.linear.z << ")"
            << ", twist.angular=(" << self.twist.angular.x << ","
            << self.twist.angular.y << "," << self.twist.angular.z << ")"
            << ", covariance.size=" << self.covariance.size() << ">";
        return oss.str();
      });

  py::class_<agibot::gdk::OdomInfo>(m, "OdomInfo")
      .def(py::init<>())
      .def_readwrite("pose", &agibot::gdk::OdomInfo::pose)
      .def_readwrite("twist", &agibot::gdk::OdomInfo::twist)
      .def_readwrite("is_stationary", &agibot::gdk::OdomInfo::is_stationary)
      .def_readwrite("acceleration", &agibot::gdk::OdomInfo::acceleration)
      .def_readwrite("ang_vel", &agibot::gdk::OdomInfo::ang_vel)
      .def_readwrite("loc_confidence", &agibot::gdk::OdomInfo::loc_confidence)
      .def_readwrite("loc_state", &agibot::gdk::OdomInfo::loc_state)
      .def_readwrite("velocity", &agibot::gdk::OdomInfo::velocity)
      .def_readwrite("velocity_body", &agibot::gdk::OdomInfo::velocity_body)
      .def_readwrite("is_sliping", &agibot::gdk::OdomInfo::is_sliping)
      .def_readwrite("orientation_euler",
                     &agibot::gdk::OdomInfo::orientation_euler)
      .def("__repr__", [](const agibot::gdk::OdomInfo& self) {
        std::ostringstream oss;
        oss << "<OdomInfo pose=(" << self.pose.pose.position.x << ","
            << self.pose.pose.position.y << "," << self.pose.pose.position.z
            << ")"
            << ", twist.linear=(" << self.twist.twist.linear.x << ","
            << self.twist.twist.linear.y << "," << self.twist.twist.linear.z
            << ")"
            << ", is_stationary=" << self.is_stationary << ", acceleration=("
            << self.acceleration.x << "," << self.acceleration.y << ","
            << self.acceleration.z << ")"
            << ", ang_vel=(" << self.ang_vel.x << "," << self.ang_vel.y << ","
            << self.ang_vel.z << ")"
            << ", orientation_euler=(" << self.orientation_euler.x << ","
            << self.orientation_euler.y << "," << self.orientation_euler.z
            << ")"
            << ", loc_confidence=" << self.loc_confidence
            << ", loc_state=" << self.loc_state << ", velocity=("
            << self.velocity.x << "," << self.velocity.y << ","
            << self.velocity.z << ")"
            << ", velocity_body=(" << self.velocity_body.x << ","
            << self.velocity_body.y << "," << self.velocity_body.z << ")"
            << ", is_sliping=" << self.is_sliping << ">";
        return oss.str();
      });
  py::class_<agibot::gdk::Transform>(m, "Transform")
      .def(py::init<>())
      .def_readwrite("translation", &agibot::gdk::Transform::translation)
      .def_readwrite("rotation", &agibot::gdk::Transform::rotation)
      .def("__repr__", [](const agibot::gdk::Transform& self) {
        std::ostringstream oss;
        oss << "<Transform translation=(" << self.translation.x << ","
            << self.translation.y << "," << self.translation.z << ")"
            << ", rotation=(" << self.rotation.x << "," << self.rotation.y
            << "," << self.rotation.z << "," << self.rotation.w << ")>";
        return oss.str();
      });
  py::class_<agibot::gdk::TransformStamped>(m, "TransformStamped")
      .def(py::init<>())
      .def_readwrite("frame_id", &agibot::gdk::TransformStamped::frame_id)
      .def_readwrite("child_frame_id",
                     &agibot::gdk::TransformStamped::child_frame_id)
      .def_readwrite("transform", &agibot::gdk::TransformStamped::transform)
      .def_readwrite("timestamp_ns",
                     &agibot::gdk::TransformStamped::timestamp_ns)
      .def("__repr__", [](const agibot::gdk::TransformStamped& self) {
        std::ostringstream oss;
        oss << "<TransformStamped frame_id='" << self.frame_id << "'"
            << ", child_frame_id='" << self.child_frame_id << "'"
            << ", transform=(" << self.transform.translation.x << ","
            << self.transform.translation.y << ","
            << self.transform.translation.z << ")"
            << ", rotation=(" << self.transform.rotation.x << ","
            << self.transform.rotation.y << "," << self.transform.rotation.z
            << "," << self.transform.rotation.w << ")"
            << ", timestamp_ns=" << self.timestamp_ns << ">";
        return oss.str();
      });
  py::class_<agibot::gdk::CameraIntrinsic>(m, "CameraIntrinsic")
      .def(py::init<>())
      .def_readwrite("intrinsic", &agibot::gdk::CameraIntrinsic::intrinsic)
      .def_readwrite("distortion", &agibot::gdk::CameraIntrinsic::distortion)
      .def("__repr__", [](const agibot::gdk::CameraIntrinsic& self) {
        std::ostringstream oss;
        oss << "<CameraIntrinsic intrinsic=(" << self.intrinsic[0] << ","
            << self.intrinsic[1] << "," << self.intrinsic[2] << ","
            << self.intrinsic[3] << ")"
            << ", distortion=(" << self.distortion[0] << ","
            << self.distortion[1] << "," << self.distortion[2] << ","
            << self.distortion[3] << "," << self.distortion[4] << ","
            << self.distortion[5] << "," << self.distortion[6] << ","
            << self.distortion[7] << ")>";
        return oss.str();
      });
  py::enum_<agibot::gdk::SensorExtrinsicType>(m, "SensorExtrinsicType")
      .value("kUnknown", agibot::gdk::SensorExtrinsicType::kUnknown)
      .value("kHeadLeftStereoToHeadRightStereo",
             agibot::gdk::SensorExtrinsicType::kHeadLeftStereoToHeadRightStereo)
      .value("kLeftHandDepthToLeftHandColor",
             agibot::gdk::SensorExtrinsicType::kLeftHandDepthToLeftHandColor)
      .value("kRightHandDepthToRightHandColor",
             agibot::gdk::SensorExtrinsicType::kRightHandDepthToRightHandColor)
      .value("kHeadDepthToHeadColor",
             agibot::gdk::SensorExtrinsicType::kHeadDepthToHeadColor)
      .value("kHeadLeftStereoToHeadLink3",
             agibot::gdk::SensorExtrinsicType::kHeadLeftStereoToHeadLink3)
      .value("kHeadRightStereoToHeadLink3",
             agibot::gdk::SensorExtrinsicType::kHeadRightStereoToHeadLink3)
      .value("kHeadLeftFisheyeToHeadLink3",
             agibot::gdk::SensorExtrinsicType::kHeadLeftFisheyeToHeadLink3)
      .value("kHeadRightFisheyeToHeadLink3",
             agibot::gdk::SensorExtrinsicType::kHeadRightFisheyeToHeadLink3)
      .value("kHeadBackFisheyeToHeadLink3",
             agibot::gdk::SensorExtrinsicType::kHeadBackFisheyeToHeadLink3)
      .value("kChassisFrontLidarToBaseLink",
             agibot::gdk::SensorExtrinsicType::kChassisFrontLidarToBaseLink)
      .value("kChassisBackLidarToBaseLink",
             agibot::gdk::SensorExtrinsicType::kChassisBackLidarToBaseLink)
      .value("kChassisBackLidarToChassisFrontLidar",
             agibot::gdk::SensorExtrinsicType::
                 kChassisBackLidarToChassisFrontLidar)
      .value("kChassisMid360ImuToChassisMid360Lidar",
             agibot::gdk::SensorExtrinsicType::
                 kChassisMid360ImuToChassisMid360Lidar)
      .value("kChassisImuToBaseLink",
             agibot::gdk::SensorExtrinsicType::kChassisImuToBaseLink)
      .value("kLeftHandRGBDToArmLEndLink",
             agibot::gdk::SensorExtrinsicType::kLeftHandRGBDToArmLEndLink)
      .value("kRightHandRGBDToArmREndLink",
             agibot::gdk::SensorExtrinsicType::kRightHandRGBDToArmREndLink)
      .value("kHeadRGBDToHeadLink3",
             agibot::gdk::SensorExtrinsicType::kHeadRGBDToHeadLink3)
      .export_values();

  py::class_<agibot::gdk::BatteryState>(m, "BatteryState")
      .def(py::init<>())
      .def_property(
          "battery_charging_status",
          [](const agibot::gdk::BatteryState& self) {
            return static_cast<int>(self.battery_charging_status);
          },
          [](agibot::gdk::BatteryState& self, int value) {
            self.battery_charging_status = static_cast<uint8_t>(value);
          })
      .def_readwrite("battery_output_voltage",
                     &agibot::gdk::BatteryState::battery_output_voltage)
      .def_readwrite("battery_output_current",
                     &agibot::gdk::BatteryState::battery_output_current)
      .def_readwrite("battery_charging_current",
                     &agibot::gdk::BatteryState::battery_charging_current)
      .def_readwrite("battery_temperature",
                     &agibot::gdk::BatteryState::battery_temperature)
      .def_readwrite("battery_soc", &agibot::gdk::BatteryState::battery_soc)
      .def_property(
          "battery_soh",
          [](const agibot::gdk::BatteryState& self) {
            return static_cast<int>(self.battery_soh);
          },
          [](agibot::gdk::BatteryState& self, int value) {
            self.battery_soh = static_cast<uint8_t>(value);
          })
      .def_property(
          "battery_short_circuit_fault_state",
          [](const agibot::gdk::BatteryState& self) {
            return static_cast<int>(self.battery_short_circuit_fault_state);
          },
          [](agibot::gdk::BatteryState& self, int value) {
            self.battery_short_circuit_fault_state =
                static_cast<uint8_t>(value);
          })
      .def_property(
          "battery_open_circuit_fault_state",
          [](const agibot::gdk::BatteryState& self) {
            return static_cast<int>(self.battery_open_circuit_fault_state);
          },
          [](agibot::gdk::BatteryState& self, int value) {
            self.battery_open_circuit_fault_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "battery_other_fault_state",
          [](const agibot::gdk::BatteryState& self) {
            return static_cast<int>(self.battery_other_fault_state);
          },
          [](agibot::gdk::BatteryState& self, int value) {
            self.battery_other_fault_state = static_cast<uint8_t>(value);
          })
      .def_readwrite("battery_outside_output_voltage",
                     &agibot::gdk::BatteryState::battery_outside_output_voltage)
      .def_property(
          "battery_outside_connection",
          [](const agibot::gdk::BatteryState& self) {
            return static_cast<int>(self.battery_outside_connection);
          },
          [](agibot::gdk::BatteryState& self, int value) {
            self.battery_outside_connection = static_cast<uint8_t>(value);
          })
      .def_property(
          "battery_outside_open_circuit_fault_state",
          [](const agibot::gdk::BatteryState& self) {
            return static_cast<int>(
                self.battery_outside_open_circuit_fault_state);
          },
          [](agibot::gdk::BatteryState& self, int value) {
            self.battery_outside_open_circuit_fault_state =
                static_cast<uint8_t>(value);
          })
      .def_property(
          "battery_switch_state",
          [](const agibot::gdk::BatteryState& self) {
            return static_cast<int>(self.battery_switch_state);
          },
          [](agibot::gdk::BatteryState& self, int value) {
            self.battery_switch_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "battery_unlock_state",
          [](const agibot::gdk::BatteryState& self) {
            return static_cast<int>(self.battery_unlock_state);
          },
          [](agibot::gdk::BatteryState& self, int value) {
            self.battery_unlock_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "battery_input_fault_state",
          [](const agibot::gdk::BatteryState& self) {
            return static_cast<int>(self.battery_input_fault_state);
          },
          [](agibot::gdk::BatteryState& self, int value) {
            self.battery_input_fault_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "battery_charging_mos_switch_state",
          [](const agibot::gdk::BatteryState& self) {
            return static_cast<int>(self.battery_charging_mos_switch_state);
          },
          [](agibot::gdk::BatteryState& self, int value) {
            self.battery_charging_mos_switch_state =
                static_cast<uint8_t>(value);
          })
      .def("__repr__", [](const agibot::gdk::BatteryState& self) {
        std::ostringstream oss;
        oss << "<BatteryState battery_charging_status="
            << static_cast<int>(self.battery_charging_status)
            << ", battery_output_voltage=" << self.battery_output_voltage
            << ", battery_output_current=" << self.battery_output_current
            << ", battery_charging_current=" << self.battery_charging_current
            << ", battery_temperature=" << self.battery_temperature
            << ", battery_soc=" << self.battery_soc
            << ", battery_soh=" << static_cast<int>(self.battery_soh)
            << ", battery_short_circuit_fault_state="
            << static_cast<int>(self.battery_short_circuit_fault_state)
            << ", battery_open_circuit_fault_state="
            << static_cast<int>(self.battery_open_circuit_fault_state)
            << ", battery_other_fault_state="
            << static_cast<int>(self.battery_other_fault_state)
            << ", battery_outside_output_voltage="
            << self.battery_outside_output_voltage
            << ", battery_outside_connection="
            << static_cast<int>(self.battery_outside_connection)
            << ", battery_outside_open_circuit_fault_state="
            << static_cast<int>(self.battery_outside_open_circuit_fault_state)
            << ", battery_switch_state="
            << static_cast<int>(self.battery_switch_state)
            << ", battery_unlock_state="
            << static_cast<int>(self.battery_unlock_state)
            << ", battery_input_fault_state="
            << static_cast<int>(self.battery_input_fault_state)
            << ", battery_charging_mos_switch_state="
            << static_cast<int>(self.battery_charging_mos_switch_state) << ">";
        return oss.str();
      });

  py::class_<agibot::gdk::ChassisPowerState>(m, "ChassisPowerState")
      .def(py::init<>())
      .def_property(
          "battery_main_power_switch_state",
          [](const agibot::gdk::ChassisPowerState& self) {
            return static_cast<int>(self.battery_main_power_switch_state);
          },
          [](agibot::gdk::ChassisPowerState& self, int value) {
            self.battery_main_power_switch_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "emergency_stop_pedal_state",
          [](const agibot::gdk::ChassisPowerState& self) {
            return static_cast<int>(self.emergency_stop_pedal_state);
          },
          [](agibot::gdk::ChassisPowerState& self, int value) {
            self.emergency_stop_pedal_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "battery_main_power_switch_fault_state",
          [](const agibot::gdk::ChassisPowerState& self) {
            return static_cast<int>(self.battery_main_power_switch_fault_state);
          },
          [](agibot::gdk::ChassisPowerState& self, int value) {
            self.battery_main_power_switch_fault_state =
                static_cast<uint8_t>(value);
          })
      .def_property(
          "emergency_stop_pedal_fault_state",
          [](const agibot::gdk::ChassisPowerState& self) {
            return static_cast<int>(self.emergency_stop_pedal_fault_state);
          },
          [](agibot::gdk::ChassisPowerState& self, int value) {
            self.emergency_stop_pedal_fault_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "chassis_power_board_state",
          [](const agibot::gdk::ChassisPowerState& self) {
            return static_cast<int>(self.chassis_power_board_state);
          },
          [](agibot::gdk::ChassisPowerState& self, int value) {
            self.chassis_power_board_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "chassis_left_traction_motor_power_state",
          [](const agibot::gdk::ChassisPowerState& self) {
            return static_cast<int>(
                self.chassis_left_traction_motor_power_state);
          },
          [](agibot::gdk::ChassisPowerState& self, int value) {
            self.chassis_left_traction_motor_power_state =
                static_cast<uint8_t>(value);
          })
      .def_property(
          "chassis_right_traction_motor_power_state",
          [](const agibot::gdk::ChassisPowerState& self) {
            return static_cast<int>(
                self.chassis_right_traction_motor_power_state);
          },
          [](agibot::gdk::ChassisPowerState& self, int value) {
            self.chassis_right_traction_motor_power_state =
                static_cast<uint8_t>(value);
          })
      .def_property(
          "chassis_left_steering_motor_power_state",
          [](const agibot::gdk::ChassisPowerState& self) {
            return static_cast<int>(
                self.chassis_left_steering_motor_power_state);
          },
          [](agibot::gdk::ChassisPowerState& self, int value) {
            self.chassis_left_steering_motor_power_state =
                static_cast<uint8_t>(value);
          })
      .def_property(
          "chassis_right_steering_motor_power_state",
          [](const agibot::gdk::ChassisPowerState& self) {
            return static_cast<int>(
                self.chassis_right_steering_motor_power_state);
          },
          [](agibot::gdk::ChassisPowerState& self, int value) {
            self.chassis_right_steering_motor_power_state =
                static_cast<uint8_t>(value);
          })
      .def_property(
          "chassis_lidar1_power_state",
          [](const agibot::gdk::ChassisPowerState& self) {
            return static_cast<int>(self.chassis_lidar1_power_state);
          },
          [](agibot::gdk::ChassisPowerState& self, int value) {
            self.chassis_lidar1_power_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "chassis_lidar2_power_state",
          [](const agibot::gdk::ChassisPowerState& self) {
            return static_cast<int>(self.chassis_lidar2_power_state);
          },
          [](agibot::gdk::ChassisPowerState& self, int value) {
            self.chassis_lidar2_power_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "chassis_ultrasonic_radar_power_state",
          [](const agibot::gdk::ChassisPowerState& self) {
            return static_cast<int>(self.chassis_ultrasonic_radar_power_state);
          },
          [](agibot::gdk::ChassisPowerState& self, int value) {
            self.chassis_ultrasonic_radar_power_state =
                static_cast<uint8_t>(value);
          })
      .def_property(
          "chassis_tof_camera_power_state",
          [](const agibot::gdk::ChassisPowerState& self) {
            return static_cast<int>(self.chassis_tof_camera_power_state);
          },
          [](agibot::gdk::ChassisPowerState& self, int value) {
            self.chassis_tof_camera_power_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "chassis_ethernet_switch_power_state",
          [](const agibot::gdk::ChassisPowerState& self) {
            return static_cast<int>(self.chassis_ethernet_switch_power_state);
          },
          [](agibot::gdk::ChassisPowerState& self, int value) {
            self.chassis_ethernet_switch_power_state =
                static_cast<uint8_t>(value);
          })
      .def_property(
          "chassis_external_power_output_state",
          [](const agibot::gdk::ChassisPowerState& self) {
            return static_cast<int>(self.chassis_external_power_output_state);
          },
          [](agibot::gdk::ChassisPowerState& self, int value) {
            self.chassis_external_power_output_state =
                static_cast<uint8_t>(value);
          })
      .def_property(
          "battery_main_power_output_switch_state",
          [](const agibot::gdk::ChassisPowerState& self) {
            return static_cast<int>(
                self.battery_main_power_output_switch_state);
          },
          [](agibot::gdk::ChassisPowerState& self, int value) {
            self.battery_main_power_output_switch_state =
                static_cast<uint8_t>(value);
          })
      .def_readwrite("battery_states",
                     &agibot::gdk::ChassisPowerState::battery_states)
      .def_property(
          "charge_plug_insert_state",
          [](const agibot::gdk::ChassisPowerState& self) {
            return static_cast<int>(self.charge_plug_insert_state);
          },
          [](agibot::gdk::ChassisPowerState& self, int value) {
            self.charge_plug_insert_state = static_cast<uint8_t>(value);
          })
      .def_readwrite("charge_plug_input_voltage",
                     &agibot::gdk::ChassisPowerState::charge_plug_input_voltage)
      .def_readwrite("charge_plug_input_current",
                     &agibot::gdk::ChassisPowerState::charge_plug_input_current)
      .def_property(
          "charge_plug_input_short_circuit_fault_state",
          [](const agibot::gdk::ChassisPowerState& self) {
            return static_cast<int>(
                self.charge_plug_input_short_circuit_fault_state);
          },
          [](agibot::gdk::ChassisPowerState& self, int value) {
            self.charge_plug_input_short_circuit_fault_state =
                static_cast<uint8_t>(value);
          })
      .def_property(
          "charge_plug_input_open_circuit_fault_state",
          [](const agibot::gdk::ChassisPowerState& self) {
            return static_cast<int>(
                self.charge_plug_input_open_circuit_fault_state);
          },
          [](agibot::gdk::ChassisPowerState& self, int value) {
            self.charge_plug_input_open_circuit_fault_state =
                static_cast<uint8_t>(value);
          })
      .def_property(
          "chassis_led_strip_power_state",
          [](const agibot::gdk::ChassisPowerState& self) {
            return static_cast<int>(self.chassis_led_strip_power_state);
          },
          [](agibot::gdk::ChassisPowerState& self, int value) {
            self.chassis_led_strip_power_state = static_cast<uint8_t>(value);
          })
      .def_readwrite(
          "chassis_power_board_temperature",
          &agibot::gdk::ChassisPowerState::chassis_power_board_temperature)
      .def_property(
          "power_48v_bus_power_on_fault_state",
          [](const agibot::gdk::ChassisPowerState& self) {
            return static_cast<int>(self.power_48v_bus_power_on_fault_state);
          },
          [](agibot::gdk::ChassisPowerState& self, int value) {
            self.power_48v_bus_power_on_fault_state =
                static_cast<uint8_t>(value);
          })
      .def_property(
          "power_poe_bus_power_on_fault_state",
          [](const agibot::gdk::ChassisPowerState& self) {
            return static_cast<int>(self.power_poe_bus_power_on_fault_state);
          },
          [](agibot::gdk::ChassisPowerState& self, int value) {
            self.power_poe_bus_power_on_fault_state =
                static_cast<uint8_t>(value);
          })
      .def_property(
          "chassis_board_12v_output_fault_state",
          [](const agibot::gdk::ChassisPowerState& self) {
            return static_cast<int>(self.chassis_board_12v_output_fault_state);
          },
          [](agibot::gdk::ChassisPowerState& self, int value) {
            self.chassis_board_12v_output_fault_state =
                static_cast<uint8_t>(value);
          })
      .def_property(
          "chassis_board_5v_output_fault_state",
          [](const agibot::gdk::ChassisPowerState& self) {
            return static_cast<int>(self.chassis_board_5v_output_fault_state);
          },
          [](agibot::gdk::ChassisPowerState& self, int value) {
            self.chassis_board_5v_output_fault_state =
                static_cast<uint8_t>(value);
          })
      .def_readwrite(
          "chassis_power_board_fault_state",
          &agibot::gdk::ChassisPowerState::chassis_power_board_fault_state)
      .def_readwrite("timestamp", &agibot::gdk::ChassisPowerState::timestamp)
      .def("__repr__", [](const agibot::gdk::ChassisPowerState& self) {
        std::ostringstream oss;
        oss << "<ChassisPowerState battery_main_power_switch_state="
            << static_cast<int>(self.battery_main_power_switch_state)
            << ", emergency_stop_pedal_state="
            << static_cast<int>(self.emergency_stop_pedal_state)
            << ", battery_main_power_switch_fault_state="
            << static_cast<int>(self.battery_main_power_switch_fault_state)
            << ", emergency_stop_pedal_fault_state="
            << static_cast<int>(self.emergency_stop_pedal_fault_state)
            << ", chassis_power_board_state="
            << static_cast<int>(self.chassis_power_board_state)
            << ", chassis_left_traction_motor_power_state="
            << static_cast<int>(self.chassis_left_traction_motor_power_state)
            << ", chassis_right_traction_motor_power_state="
            << static_cast<int>(self.chassis_right_traction_motor_power_state)
            << ", chassis_left_steering_motor_power_state="
            << static_cast<int>(self.chassis_left_steering_motor_power_state)
            << ", chassis_right_steering_motor_power_state="
            << static_cast<int>(self.chassis_right_steering_motor_power_state)
            << ", chassis_lidar1_power_state="
            << static_cast<int>(self.chassis_lidar1_power_state)
            << ", chassis_lidar2_power_state="
            << static_cast<int>(self.chassis_lidar2_power_state)
            << ", chassis_ultrasonic_radar_power_state="
            << static_cast<int>(self.chassis_ultrasonic_radar_power_state)
            << ", chassis_tof_camera_power_state="
            << static_cast<int>(self.chassis_tof_camera_power_state)
            << ", chassis_ethernet_switch_power_state="
            << static_cast<int>(self.chassis_ethernet_switch_power_state)
            << ", chassis_external_power_output_state="
            << static_cast<int>(self.chassis_external_power_output_state)
            << ", battery_main_power_output_switch_state="
            << static_cast<int>(self.battery_main_power_output_switch_state)
            << ", charge_plug_insert_state="
            << static_cast<int>(self.charge_plug_insert_state)
            << ", charge_plug_input_voltage=" << self.charge_plug_input_voltage
            << ", charge_plug_input_current=" << self.charge_plug_input_current
            << ", charge_plug_input_short_circuit_fault_state="
            << static_cast<int>(
                   self.charge_plug_input_short_circuit_fault_state)
            << ", charge_plug_input_open_circuit_fault_state="
            << static_cast<int>(self.charge_plug_input_open_circuit_fault_state)
            << ", chassis_led_strip_power_state="
            << static_cast<int>(self.chassis_led_strip_power_state)
            << ", chassis_power_board_temperature="
            << self.chassis_power_board_temperature
            << ", power_48v_bus_power_on_fault_state="
            << static_cast<int>(self.power_48v_bus_power_on_fault_state)
            << ", power_poe_bus_power_on_fault_state="
            << static_cast<int>(self.power_poe_bus_power_on_fault_state)
            << ", chassis_board_12v_output_fault_state="
            << static_cast<int>(self.chassis_board_12v_output_fault_state)
            << ", chassis_board_5v_output_fault_state="
            << static_cast<int>(self.chassis_board_5v_output_fault_state)
            << ", chassis_power_board_fault_state="
            << self.chassis_power_board_fault_state;
        for (const auto& battery_state : self.battery_states) {
          oss << "<BatteryState battery_charging_status="
              << static_cast<int>(battery_state.battery_charging_status);
          oss << ", battery_output_voltage="
              << battery_state.battery_output_voltage;
          oss << ", battery_output_current="
              << battery_state.battery_output_current;
          oss << ", battery_charging_current="
              << battery_state.battery_charging_current;
          oss << ", battery_temperature=" << battery_state.battery_temperature;
          oss << ", battery_soc=" << battery_state.battery_soc;
          oss << ", battery_soh="
              << static_cast<int>(battery_state.battery_soh);
          oss << ", battery_short_circuit_fault_state="
              << static_cast<int>(
                     battery_state.battery_short_circuit_fault_state);
          oss << ", battery_open_circuit_fault_state="
              << static_cast<int>(
                     battery_state.battery_open_circuit_fault_state);
          oss << ", battery_other_fault_state="
              << static_cast<int>(battery_state.battery_other_fault_state);
          oss << ", battery_outside_output_voltage="
              << battery_state.battery_outside_output_voltage;
          oss << ", battery_outside_connection="
              << static_cast<int>(battery_state.battery_outside_connection);
          oss << ", battery_outside_open_circuit_fault_state="
              << static_cast<int>(
                     battery_state.battery_outside_open_circuit_fault_state);
          oss << ", battery_switch_state="
              << static_cast<int>(battery_state.battery_switch_state);
          oss << ", battery_unlock_state="
              << static_cast<int>(battery_state.battery_unlock_state);
          oss << ", battery_input_fault_state="
              << static_cast<int>(battery_state.battery_input_fault_state);
          oss << ", battery_charging_mos_switch_state="
              << static_cast<int>(
                     battery_state.battery_charging_mos_switch_state)
              << ">";
        }
        oss << ">";
        return oss.str();
      });

  py::class_<agibot::gdk::ChestPowerState>(m, "ChestPowerState")
      .def(py::init<>())
      .def_property(
          "power_onoff_req",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(self.power_onoff_req);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.power_onoff_req = static_cast<uint8_t>(value);
          })
      .def_property(
          "emergency_stop_button_req",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(self.emergency_stop_button_req);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.emergency_stop_button_req = static_cast<uint8_t>(value);
          })
      .def_property(
          "power_switch_fault_state",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(self.power_switch_fault_state);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.power_switch_fault_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "emergency_stop_button_fault_state",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(self.emergency_stop_button_fault_state);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.emergency_stop_button_fault_state =
                static_cast<uint8_t>(value);
          })
      .def_property(
          "power_full_low_req",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(self.power_full_low_req);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.power_full_low_req = static_cast<uint8_t>(value);
          })
      .def_property(
          "chest_power_board_power_state",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(self.chest_power_board_power_state);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.chest_power_board_power_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "domain_controller_power_state",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(self.domain_controller_power_state);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.domain_controller_power_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "head_interactive_board_power_state",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(self.head_interactive_board_power_state);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.head_interactive_board_power_state =
                static_cast<uint8_t>(value);
          })
      .def_property(
          "curved_screen_power_state",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(self.curved_screen_power_state);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.curved_screen_power_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "head_yaw_motor_power_state",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(self.head_yaw_motor_power_state);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.head_yaw_motor_power_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "head_pitch_motor_power_state",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(self.head_pitch_motor_power_state);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.head_pitch_motor_power_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "head_roll_motor_power_state",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(self.head_roll_motor_power_state);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.head_roll_motor_power_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "waist_yaw_motor_power_state",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(self.waist_yaw_motor_power_state);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.waist_yaw_motor_power_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "head_motor_short_circuit_fault_state",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(self.head_motor_short_circuit_fault_state);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.head_motor_short_circuit_fault_state =
                static_cast<uint8_t>(value);
          })
      .def_property(
          "waist_pitch_motor_power_state",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(self.waist_pitch_motor_power_state);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.waist_pitch_motor_power_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "leg_bending1_motor_power_state",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(self.leg_bending1_motor_power_state);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.leg_bending1_motor_power_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "leg_bending2_motor_power_state",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(self.leg_bending2_motor_power_state);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.leg_bending2_motor_power_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "leg_bending3_motor_power_state",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(self.leg_bending3_motor_power_state);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.leg_bending3_motor_power_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "waist_motor_short_circuit_fault_state",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(self.waist_motor_short_circuit_fault_state);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.waist_motor_short_circuit_fault_state =
                static_cast<uint8_t>(value);
          })
      .def_property(
          "left_arm_power_state",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(self.left_arm_power_state);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.left_arm_power_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "left_arm_motor_short_circuit_fault_state",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(
                self.left_arm_motor_short_circuit_fault_state);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.left_arm_motor_short_circuit_fault_state =
                static_cast<uint8_t>(value);
          })
      .def_property(
          "left_arm_brake_enable_state",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(self.left_arm_brake_enable_state);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.left_arm_brake_enable_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "right_arm_power_state",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(self.right_arm_power_state);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.right_arm_power_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "right_arm_motor_short_circuit_fault_state",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(
                self.right_arm_motor_short_circuit_fault_state);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.right_arm_motor_short_circuit_fault_state =
                static_cast<uint8_t>(value);
          })
      .def_property(
          "right_arm_brake_enable_state",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(self.right_arm_brake_enable_state);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.right_arm_brake_enable_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "fan_power_state",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(self.fan_power_state);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.fan_power_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "chest_power_board_fan_fault_state",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(self.chest_power_board_fan_fault_state);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.chest_power_board_fan_fault_state =
                static_cast<uint8_t>(value);
          })
      .def_property(
          "body_fan1_fault_state",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(self.body_fan1_fault_state);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.body_fan1_fault_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "body_fan2_fault_state",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(self.body_fan2_fault_state);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.body_fan2_fault_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "body_fan3_fault_state",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(self.body_fan3_fault_state);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.body_fan3_fault_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "body_fan4_fault_state",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(self.body_fan4_fault_state);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.body_fan4_fault_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "upper_body_led_strip_power_state",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(self.upper_body_led_strip_power_state);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.upper_body_led_strip_power_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "poe_power_state",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(self.poe_power_state);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.poe_power_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "ipad_power_state",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(self.ipad_power_state);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.ipad_power_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "chest_reserved_lidar_power_state",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(self.chest_reserved_lidar_power_state);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.chest_reserved_lidar_power_state = static_cast<uint8_t>(value);
          })
      .def_property(
          "chest_power_board_temperature",
          [](const agibot::gdk::ChestPowerState& self) {
            return self.chest_power_board_temperature;
          },
          [](agibot::gdk::ChestPowerState& self, float value) {
            self.chest_power_board_temperature = value;
          })
      .def_property(
          "chest_power_board_fault_state",
          [](const agibot::gdk::ChestPowerState& self) {
            return static_cast<int>(self.chest_power_board_fault_state);
          },
          [](agibot::gdk::ChestPowerState& self, int value) {
            self.chest_power_board_fault_state = static_cast<uint32_t>(value);
          })
      .def("__repr__", [](const agibot::gdk::ChestPowerState& self) {
        std::ostringstream oss;
        oss << "<ChestPowerState power_onoff_req="
            << static_cast<int>(self.power_onoff_req)
            << ", emergency_stop_button_req="
            << static_cast<int>(self.emergency_stop_button_req)
            << ", power_switch_fault_state="
            << static_cast<int>(self.power_switch_fault_state)
            << ", emergency_stop_button_fault_state="
            << static_cast<int>(self.emergency_stop_button_fault_state)
            << ", power_full_low_req="
            << static_cast<int>(self.power_full_low_req)
            << ", chest_power_board_power_state="
            << static_cast<int>(self.chest_power_board_power_state)
            << ", domain_controller_power_state="
            << static_cast<int>(self.domain_controller_power_state)
            << ", head_interactive_board_power_state="
            << static_cast<int>(self.head_interactive_board_power_state)
            << ", curved_screen_power_state="
            << static_cast<int>(self.curved_screen_power_state)
            << ", head_yaw_motor_power_state="
            << static_cast<int>(self.head_yaw_motor_power_state)
            << ", head_pitch_motor_power_state="
            << static_cast<int>(self.head_pitch_motor_power_state)
            << ", head_roll_motor_power_state="
            << static_cast<int>(self.head_roll_motor_power_state)
            << ", waist_yaw_motor_power_state="
            << static_cast<int>(self.waist_yaw_motor_power_state)
            << ", head_motor_short_circuit_fault_state="
            << static_cast<int>(self.head_motor_short_circuit_fault_state)
            << ", waist_pitch_motor_power_state="
            << static_cast<int>(self.waist_pitch_motor_power_state)
            << ", leg_bending1_motor_power_state="
            << static_cast<int>(self.leg_bending1_motor_power_state)
            << ", leg_bending2_motor_power_state="
            << static_cast<int>(self.leg_bending2_motor_power_state)
            << ", leg_bending3_motor_power_state="
            << static_cast<int>(self.leg_bending3_motor_power_state)
            << ", waist_motor_short_circuit_fault_state="
            << static_cast<int>(self.waist_motor_short_circuit_fault_state)
            << ", left_arm_power_state="
            << static_cast<int>(self.left_arm_power_state)
            << ", left_arm_motor_short_circuit_fault_state="
            << static_cast<int>(self.left_arm_motor_short_circuit_fault_state)
            << ", left_arm_brake_enable_state="
            << static_cast<int>(self.left_arm_brake_enable_state)
            << ", right_arm_power_state="
            << static_cast<int>(self.right_arm_power_state)
            << ", right_arm_motor_short_circuit_fault_state="
            << static_cast<int>(self.right_arm_motor_short_circuit_fault_state)
            << ", right_arm_brake_enable_state="
            << static_cast<int>(self.right_arm_brake_enable_state)
            << ", fan_power_state=" << static_cast<int>(self.fan_power_state)
            << ", chest_power_board_fan_fault_state="
            << static_cast<int>(self.chest_power_board_fan_fault_state)
            << ", body_fan1_fault_state="
            << static_cast<int>(self.body_fan1_fault_state)
            << ", body_fan2_fault_state="
            << static_cast<int>(self.body_fan2_fault_state)
            << ", body_fan3_fault_state="
            << static_cast<int>(self.body_fan3_fault_state)
            << ", body_fan4_fault_state="
            << static_cast<int>(self.body_fan4_fault_state)
            << ", upper_body_led_strip_power_state="
            << static_cast<int>(self.upper_body_led_strip_power_state)
            << ", poe_power_state=" << static_cast<int>(self.poe_power_state)
            << ", ipad_power_state=" << static_cast<int>(self.ipad_power_state)
            << ", chest_reserved_lidar_power_state="
            << static_cast<int>(self.chest_reserved_lidar_power_state)
            << ", chest_power_board_temperature="
            << self.chest_power_board_temperature
            << ", chest_power_board_fault_state="
            << self.chest_power_board_fault_state << ">";
        return oss.str();
      });

  py::enum_<agibot::gdk::Language>(m, "Language")
      .value("kLanguageChinese", agibot::gdk::Language::kLanguageChinese)
      .value("kLanguageEnglish", agibot::gdk::Language::kLanguageEnglish)
      .export_values();

  py::enum_<agibot::gdk::CallRequest>(m, "CallRequest")
      .value("kCallConnectStart", agibot::gdk::CallRequest::kCallConnectStart)
      .value("kCallConnectFinish", agibot::gdk::CallRequest::kCallConnectFinish)
      .export_values();

  py::class_<agibot::gdk::VoiceSettings>(m, "VoiceSettings")
      .def(py::init<>())
      .def_readwrite("volume", &agibot::gdk::VoiceSettings::volume)
      .def_readwrite("speech_rate", &agibot::gdk::VoiceSettings::speech_rate)
      .def_readwrite("voice_tone", &agibot::gdk::VoiceSettings::voice_tone)
      .def_readwrite("is_curr_setting",
                     &agibot::gdk::VoiceSettings::is_curr_setting)
      .def("__repr__", [](const agibot::gdk::VoiceSettings& self) {
        std::ostringstream oss;
        oss << "<VoiceSettings volume=" << self.volume
            << ", speech_rate=" << self.speech_rate
            << ", voice_tone=" << self.voice_tone
            << ", is_curr_setting=" << self.is_curr_setting << ">";
        return oss.str();
      });

  py::class_<agibot::gdk::VoiceFuncStatus>(m, "VoiceFuncStatus")
      .def(py::init<>())
      .def_readwrite("func_status", &agibot::gdk::VoiceFuncStatus::func_status)
      .def_readwrite("wakeup_status",
                     &agibot::gdk::VoiceFuncStatus::wakeup_status)
      .def_readwrite("requester", &agibot::gdk::VoiceFuncStatus::requester)
      .def_readwrite("wakeup_enabled",
                     &agibot::gdk::VoiceFuncStatus::wakeup_enabled)
      .def_readwrite("display_enabled",
                     &agibot::gdk::VoiceFuncStatus::display_enabled)
      .def_readwrite("audio_enabled",
                     &agibot::gdk::VoiceFuncStatus::audio_enabled)
      .def_readwrite("en_settings", &agibot::gdk::VoiceFuncStatus::en_settings)
      .def_readwrite("cn_settings", &agibot::gdk::VoiceFuncStatus::cn_settings)
      .def_readwrite("timestamp", &agibot::gdk::VoiceFuncStatus::timestamp)
      .def("__repr__", [](const agibot::gdk::VoiceFuncStatus& self) {
        std::ostringstream oss;
        oss << "<VoiceFuncStatus func_status=" << self.func_status
            << ", wakeup_status=" << self.wakeup_status
            << ", requester=" << self.requester
            << ", wakeup_enabled=" << self.wakeup_enabled
            << ", display_enabled=" << self.display_enabled
            << ", audio_enabled=" << self.audio_enabled
            << ", en_settings.volume=" << self.en_settings.volume
            << ", en_settings.speech_rate=" << self.en_settings.speech_rate
            << ", en_settings.voice_tone=" << self.en_settings.voice_tone
            << ", en_settings.is_curr_setting="
            << self.en_settings.is_curr_setting
            << ", cn_settings.volume=" << self.cn_settings.volume
            << ", cn_settings.speech_rate=" << self.cn_settings.speech_rate
            << ", cn_settings.voice_tone=" << self.cn_settings.voice_tone
            << ", cn_settings.is_curr_setting="
            << self.cn_settings.is_curr_setting
            << ", timestamp=" << self.timestamp << ">";
        return oss.str();
      });
}
