#pragma once

#include <array>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "data_view.h"

namespace agibot {
namespace gdk {

/// @enum GDKRes
/// @brief result of GDK functions
/// @details GDK result
enum class GDKRes {
  kSuccess = 0,        ///< function call success
  kInvalidInput = 1,   ///< invalid input parameter
  kInvalidOutput = 2,  ///< invalid output parameter
  kRuntimeError = 3,   ///< runtime error
  kUnknown = 4,        ///< unknown error
};

/// @enum CameraType
/// @brief camera type
/// @details camera type
enum class CameraType {
  kCameraUnknown = 0,         ///< unknown camera
  kHeadBackFisheye = 1,       ///< head back fisheye camera
  kHeadLeftFisheye = 2,       ///< head left fisheye camera
  kHeadRightFisheye = 3,      ///< head right fisheye camera
  kHeadStereoLeft = 4,        ///< head stereo left camera
  kHeadStereoRight = 5,       ///< head stereo right camera
  kHandLeftColor = 6,         ///< hand left camera
  kHandRightColor = 7,        ///< hand right camera
  kHeadColor = 8,             ///< head color camera
  kHeadDepth = 9,             ///< head depth camera
  kHandLeftDepth = 10,        ///< hand left depth camera
  kHandRightDepth = 11,       ///< hand right depth camera
  kHandLeftUpperColor = 12,   ///< hand left upper color camera
  kHandRightUpperColor = 13,  ///< hand right upper color camera
  kHandLeftLowerColor = 14,   ///< hand left lower color camera
  kHandRightLowerColor = 15,  ///< hand right lower color camera
  kHandLeftUpperDepth = 16,   ///< hand left upper depth camera
  kHandRightUpperDepth = 17,  ///< hand right upper depth camera
  kHandLeftLowerDepth = 18,   ///< hand left lower depth camera
  kHandRightLowerDepth = 19,  ///< hand right lower depth camera
};

/// @enum LidarType
/// @brief lidar type
/// @details lidar type
enum class LidarType {
  kLidarUnknown = 0,  ///< unknown lidar
  kLidarFront = 1,    ///< front lidar
  kLidarBack = 2,     ///< back lidar
};

enum class ImuType {
  kImuUnknown = 0,  ///< unknown imu
  kImuFront = 1,    ///< front imu
  kImuBack = 2,     ///< back imu
  kImuChassis = 3,  ///< chassis imu
};

enum class EndEffectorControlGroup {
  kUnknown = 0,              ///< unknown group
  kLeftArm = 4,              ///< left arm
  kRightArm = 8,             ///< right arm
  kBothArms = 12,            ///< both arms
  kLeftArmWaistLift = 20,    ///< left arm + waist + lift
  kRightArmWaistLift = 24,   ///< right arm + waist + lift
  kBothArmsWaistLift = 28,   ///< both arms + waist + lift
  kLeftArmWaistPitch = 36,   ///< left arm + waist pitch
  kRightArmWaistPitch = 40,  ///< right arm + waist pitch
  kBothArmsWaistPitch = 44,  ///< both arms + waist pitch
  kLeftArmWaist = 52,        ///< left arm + waist
  kRightArmWaist = 56,       ///< right arm + waist
  kBothArmsWaist = 60,       ///< both arms + waist
};

/// @struct UltrasonicRadarData
/// @brief ultrasonic radar data
/// @details ultrasonic radar, distance and fault state
struct UltrasonicRadarData {
  uint32_t id{};           ///< ultrasonic_radar_id
  uint32_t distance_mm{};  ///< distance in millimeters
  uint8_t fault_state{};   ///< fault state
};

/// @struct UltrasonicRadars
/// @brief ultrasonic radars data
/// @details ultrasonic radars data, timestamp_ns and ultrasonic_radar_datas
/// @note timestamp_ns is the timestamp of the chassis sensors
struct UltrasonicRadars {
  uint64_t timestamp_ns{0};  ///< timestamp in nanoseconds
  std::vector<UltrasonicRadarData>
      ultrasonic_radar_datas;  ///< ultrasonic radar datas
};

/// @struct Point2d
/// @brief 2D point
/// @details 2D point
struct Point2d {
  double x{};
  double y{};
};

/// @struct Point3d
/// @brief 3D point
/// @details 3D point
struct Point3d {
  double x{};
  double y{};
  double z{};
};

/// @struct Vector3
/// @brief 3D vector
/// @details 3D vector
struct Vector3 {
  double x{};
  double y{};
  double z{};
};

/// @struct Quaternion
/// @brief robot quaternion
/// @details robot quaternion, x, y, z and w
struct Quaternion {
  double x{};
  double y{};
  double z{};
  double w{};
};

/// @struct Pose
/// @brief robot pose
/// @details robot pose, position and orientation
struct Pose {
  Vector3 position{};
  Quaternion orientation{};
};

/// @struct Twist
/// @brief twist
/// @details twist, linear and angular velocity
struct Twist {
  Vector3 linear{};   ///< linear velocity (m/s)
  Vector3 angular{};  ///< angular velocity (rad/s)
};

/// @struct Wrench
/// @brief wrench
/// @details wrench, force and torque
struct Wrench {
  Vector3 force{};   ///< force (N)
  Vector3 torque{};  ///< torque (N.m)
};

/// @struct ComplianceParam
/// @brief 阻抗/顺应参数集合
/// @details 与 genie_msgs::msg::ComplianceParam 字段一一对应
struct ComplianceParam {
  double translational_stiffness{};
  double translational_damping{};
  double rotational_stiffness{};
  double rotational_damping{};
  double nullspace_stiffness{};
  double joint1_nullspace_stiffness{};
  double translational_clip_neg_x{};
  double translational_clip_neg_y{};
  double translational_clip_neg_z{};
  double translational_clip_x{};
  double translational_clip_y{};
  double translational_clip_z{};
  double rotational_clip_neg_x{};
  double rotational_clip_neg_y{};
  double rotational_clip_neg_z{};
  double rotational_clip_x{};
  double rotational_clip_y{};
  double rotational_clip_z{};
  double translational_ki{};
  double rotational_ki{};
};

/// @struct PointField
/// @brief point field
/// @details point field, name, offset, datatype and count
struct PointField {
  std::string name{};   // point field name (x, y, z, intensity, etc.)
  uint32_t offset{0};   // point field offset
  uint8_t datatype{0};  // point field datatype
  uint32_t count{1};    // point field count
};

/// @struct Image
/// @brief image related information
/// @details image, width, height, encoding, color format, bit depth, data view
/// and timestamp
struct Image {
  uint32_t width{0};   ///< image width
  uint32_t height{0};  ///< image height

  enum class Encoding : uint8_t {
    UNCOMPRESSED,  ///< uncompressed
    JPEG,          ///< JPEG
    PNG            ///< PNG
  } encoding{Encoding::UNCOMPRESSED};

  enum class ColorFormat : uint8_t {
    RGB,
    BGR,
    RGBA,
    BGRA,

    YUV420,
    YUV422,
    YUV444,
    NV12,
    NV21,

    GRAY8,
    GRAY16,

    BAYER_RGGB,
    BAYER_BGGR,
    BAYER_GBRG,
    BAYER_GRBG,

    RS2_FORMAT_Z16
  } color_format{ColorFormat::RGB};

  uint8_t bit_depth{8};  ///< bit depth

  DataView data_view{};      ///< image data view
  uint64_t timestamp_ns{0};  ///< image timestamp(ns)
};

/// @struct PointCloud
/// @brief point cloud
/// @details point cloud, width, height, fields, point step, row step, is
/// bigendian and is dense
struct PointCloud {
  int width{0};   ///< point cloud width
  int height{0};  ///< point cloud height

  std::vector<PointField> fields{};  ///< point cloud fields
  int point_step{0};                 ///< point step
  int row_step{0};                   ///< row step
  bool is_bigendian{false};          ///< is bigendian
  bool is_dense{true};               ///< is dense

  DataView data_view{};      ///< point cloud data view
  uint64_t timestamp_ns{0};  ///< point cloud timestamp(ns)
};

/// @struct LatencyStats
/// @brief latency stats
/// @details latency stats, max latency, average latency, 99th percentile
/// latency and 99.99th percentile latency
struct LatencyStats {
  double max_latency_ms{0.0};    ///< max latency(ms)
  double avg_latency_ms{0.0};    ///< average latency(ms)
  double p99_latency_ms{0.0};    ///< 99th percentile latency(ms)
  double p999_latency_ms{0.0};   ///< 99.9th percentile latency(ms)
  double p9999_latency_ms{0.0};  ///< 99.99th percentile latency(ms)
};

/// @struct ImuData
/// @brief imu data
/// @details imu data, orientation, orientation covariance, angular velocity,
/// angular velocity covariance, linear acceleration and linear acceleration
/// covariance
struct ImuData {
  Vector3 angular_velocity{};     ///< imu current angular velocity
  Vector3 linear_acceleration{};  ///< imu current linear acceleration
  uint64_t timestamp_ns{0};       ///< imu timestamp(ns)
};

/// @struct JointState
/// @brief joint state
/// @details joint state related information
struct JointState {
  std::string name{};
  uint32_t mode{};
  double position{};
  double velocity{};
  double effort{};
  double motor_position{};
  double motor_velocity{};
  double motor_current{};
  uint32_t error_code{};
};

/// @struct JointStates
/// @brief joint states of robot
/// @details joint states related information
struct JointStates {
  size_t nums{};                     ///< number of joint states
  std::string target_type{};         ///< target type
  std::string group{};               ///< group
  std::vector<JointState> states{};  ///< joint states
  uint64_t timestamp{};              ///< joint states timestamp(ns)
};

struct JointServoControlReq {
  double control_period{0.0};  ///< joint servo control request control_period
  std::vector<std::string> joint_names{};  ///< joint servo control request joint names
  std::vector<double> joint_positions{};  ///< joint servo control request joint positions
  std::vector<double> joint_velocities{};  ///< joint servo control request joint velocities
};

/// @struct MotorState
/// @brief motor state
/// @details motor state related information
struct MotorState {
  uint32_t id = 0;
  bool enable = false;
  double position = 0.0;
  double velocity = 0.0;
  double effort = 0.0;
  float current = 0.0f;
  float voltage = 0.0f;
  float temperature = 0.0f;
  uint32_t status = 0;
  uint32_t err_code = 0;
};

/// @struct EndState
/// @brief end effector state
/// @details end effector state related information
struct EndState {
  bool controlled{};
  uint32_t type{};
  std::vector<std::string> names{};
  std::vector<MotorState> end_states{};
};

/// @struct DualEndState
/// @brief left/right end effector state
/// @details left/right end effector state related information
struct DualEndState {
  EndState left_end_state{};
  EndState right_end_state{};
};

/// @struct WholeBodyStatus
/// @brief whole body status of robot
/// @details whole body status related information
struct WholeBodyStatus {
  uint32_t right_arm_error{0};
  uint32_t left_arm_error{0};
  bool right_arm_control{false};
  bool left_arm_control{false};
  bool right_arm_estop{false};
  bool left_arm_estop{false};
  uint32_t right_end_error{0};
  uint32_t left_end_error{0};

  std::string right_end_model{};  ///< right end effector type
  std::string left_end_model{};   ///< left end effector type

  uint32_t waist_error{0};  ///< waist state

  uint32_t lift_error{0};  ///< lift state

  uint32_t neck_error{0};  ///< neck state

  uint32_t chassis_error{0};  ///< chassis state

  uint64_t timestamp{};
};

/// @struct MotionControlStatus
/// @brief motion control status
/// @details motion control status related information
struct MotionControlStatus {
  std::vector<std::string> frame_names{};
  std::vector<Pose> frame_poses{};
  std::vector<std::string> collision_pairs_1{};
  std::vector<std::string> collision_pairs_2{};
  uint8_t mode{};
  uint8_t error_code{};
  std::string error_msg{};
  std::vector<Twist> twists{};
  std::vector<Wrench> wrenches{};
};

/// @struct JointControlReq
/// @brief joint control request
/// @details joint control request related information
struct JointControlReq {
  double life_time{0.0};  ///< joint control request lifetime
  std::vector<std::string>
      joint_names{};  ///< joint control request joint names
  std::vector<double>
      joint_positions{};  ///< joint control request joint positions
  std::vector<double> joint_velocities{};

  std::string detail{};
};

/// @struct ReactiveControl
/// @brief reactive control
/// @details reactive control related information


/// @struct OccupancyGrid
/// @brief map infomation
/// @details map related information
struct OccupancyGrid {
  uint32_t width{};            ///< map width
  uint32_t height{};           ///< map height
  float resolution{};          ///< map resolution
  Pose origin{};               ///< The origin of the map
  std::vector<int8_t> data{};  ///< map data
  uint64_t timestamp_ns{0};    ///< map timestamp(ns)
};

/// @struct GuidePtInfo
/// @brief guide point information
/// @details guide point information related information
struct GuidePtInfo {
  uint32_t id{};             ///< guide point id
  Pose pt{};                 ///< guide point pose
  uint32_t type{};           ///< guide point type
  uint64_t timestamp_ns{0};  ///< guide point timestamp(ns)
};

/// @struct MapInfo
/// @brief map information
/// @details map information related information
struct MapInfo {
  Vector3 gravity{};                          ///< gravity vector
  PointCloud ground_cloud{};                  ///< 3d ground cloud map
  PointCloud nonground_cloud{};               ///< 3d no ground cloud map
  OccupancyGrid grid_map{};                   ///< 2d grid map
  std::vector<std::vector<Point3d>> walls{};  ///< walls in map
  std::vector<std::vector<Point3d>>
      infeasible_areas{};                ///< infeasible areas in map
  std::vector<GuidePtInfo> guide_pts{};  ///< guide points
  uint32_t status{};                     ///< map status
  std::string name{};                    ///< map name
  uint32_t id{};                         ///< map id
  uint32_t counter{};                    ///< map counter
  uint64_t timestamp_ns{0};              ///< map timestamp(ns)
};

/// @struct UpdateMapInfo
/// @brief information to update map
/// @details update map information related information
struct UpdateMapInfo {
  uint32_t id{};
  std::vector<std::vector<Point3d>> remove_areas{};  ///< remove areas in map
  std::vector<std::vector<Point3d>> walls{};         ///< walls in map
  std::vector<std::vector<Point3d>>
      infeasible_areas{};                ///< infeasible areas in map
  std::vector<GuidePtInfo> guide_pts{};  ///< guide points
  uint32_t counter{};                    ///< map counter
  std::string name{};                    ///< map name
};

/// @struct MapName
/// @brief map name
/// @details map name related information
struct MapName {
  uint32_t id{};       ///< map id
  std::string name{};  ///< map name
  bool is_curr_map{};  ///< if current map
};

/// @struct NaviReq
/// @brief navigation request
/// @details navigation request related information
struct NaviReq {
  Pose target{};             ///< navigation target
  uint64_t timestamp_ns{0};  ///< navigation timestamp(ns)
};

/// @struct PNCTaskState
/// @brief pnc task state
/// @details pnc task state related information
struct PNCTaskState {
  uint32_t id{};     ///< pnc task id
  uint32_t state{};  ///< pnc task state, 0: idle, 1: starting, 2: running, 3:
                     ///< pausing, 4: paused, 5: resuming, 6: canceling, 7:
                     ///< canceled, 8: fail, 9: success
  uint32_t type{};  ///< pnc task type, 0: idle, 1: normal navigation, 2: remote
                    ///< control
  std::string message{};  ///< pnc task message
};

/// @struct PoseWithCovariance
/// @brief pose with covariance
/// @details pose with covariance related information
struct PoseWithCovariance {
  Pose pose{};
  std::vector<double> covariance{};
};

/// @struct TwistWithCovariance
/// @brief twist with covariance
/// @details twist with covariance related information
struct TwistWithCovariance {
  Twist twist{};
  std::vector<double> covariance{};
};

/// @struct OdomInfo
/// @brief odom info
/// @details odom info related information
struct OdomInfo {
  PoseWithCovariance pose{};    ///< robot current pose
  TwistWithCovariance twist{};  ///< robot current twist
  bool is_stationary{};         ///< robot if stationary
  bool is_sliping{};            ///< robot if slipping
  int32_t loc_confidence{};     ///< robot location confidence
  int32_t loc_state{};          ///< robot location state
  Vector3 velocity{};           ///< robot current velocity
  Vector3 velocity_body{};      ///< robot current body velocity
  Vector3 acceleration{};       ///< robot current acceleration
  Vector3 ang_vel{};            ///< robot current angular velocity
  Vector3 orientation_euler{};  ///< robot current orientation euler
};

/// @struct EndEffectorPose
/// @brief end effector pose control
/// @details end effector pose control related information
struct EndEffectorPose {
  double life_time{0.0};  ///< end effector pose control lifetime
  int32_t group{};  ///< control group, 0: unknown, 4: left arm, 8: right arm,
                    ///< 12: both arms
  Pose left_end_effector_pose{};   ///< left end effector pose
  Pose right_end_effector_pose{};  ///< right end effector pose
};

/// @struct Transform
/// @brief transform
/// @details transform related information
struct Transform {
  Vector3 translation{};  ///< translation
  Quaternion rotation{};  ///< rotation
};

/// @struct Transform Stamped
/// @brief transform stamped
/// @details transform stamped related information
struct TransformStamped {
  std::string frame_id{};        ///< frame id
  std::string child_frame_id{};  ///< child frame id
  Transform transform{};         ///< transform
  uint64_t timestamp_ns{0};      ///< transform timestamp(ns)
};

/// @struct CameraIntrinsic
/// @brief camera intrinsic
/// @details camera intrinsic related information
struct CameraIntrinsic {
  std::vector<double> intrinsic{};  ///< camera intrinsic, fx, fy, cx, cy
  std::vector<double>
      distortion{};  ///< camera distortion, k1, k2, p1, p2, k3, k4, k5, k6
};

enum class SensorExtrinsicType {
  kUnknown = 0,
  kHeadLeftStereoToHeadRightStereo,
  kLeftHandDepthToLeftHandColor,
  kRightHandDepthToRightHandColor,
  kHeadDepthToHeadColor,
  kHeadLeftStereoToHeadLink3,
  kHeadRightStereoToHeadLink3,
  kHeadLeftFisheyeToHeadLink3,
  kHeadRightFisheyeToHeadLink3,
  kHeadBackFisheyeToHeadLink3,
  kChassisFrontLidarToBaseLink,
  kChassisBackLidarToBaseLink,
  kChassisBackLidarToChassisFrontLidar,
  kChassisMid360ImuToChassisMid360Lidar,
  kChassisImuToBaseLink,
  kLeftHandRGBDToArmLEndLink,
  kRightHandRGBDToArmREndLink,
  kHeadRGBDToHeadLink3
};

/// @enum BundleDType
/// @brief bundle tensor dtype
/// @details supported dtypes for bundle tensor
enum class BundleDType : uint8_t {
  UNKNOWN = 0,
  FLOAT16 = 1,
  FLOAT32 = 2,
  FLOAT64 = 3,
  INT8 = 4,
  INT16 = 5,
  INT32 = 6,
  INT64 = 7,
  UINT8 = 8,
  UINT16 = 9,
  UINT32 = 10,
  UINT64 = 11,
  STRING = 12,
};

/// @struct BundleTensor
/// @brief bundle tensor container
/// @details stores dtype, shape and raw bytes (lazy decode on demand)
struct BundleTensor {
  BundleDType dtype{BundleDType::FLOAT32};
  std::vector<int64_t> shape{};
  DataView data_view{};  ///< bundle data view
};

/// @struct BundleData
/// @brief bundle data package
/// @details key-value tensors with timestamp
struct BundleData {
  std::unordered_map<std::string, BundleTensor> bundle_info{};
  uint64_t timestamp_ns{0};
};

/// @struct RetargetInfo
/// @brief retarget info
/// @details retarget info related information
struct RetargetInfo {
  // 控制组序号
  uint8_t group_id{};  // 必填项
  // 发出控制源
  uint8_t input_type{54};  // 54: GDK本身默认值
  // 输出类型
  uint8_t control_type{};  // 必填项
  // 末端控制的base frame
  std::string frame_id{"base_link"};
  std::vector<std::string> target_frame_names{};
  // 模式 0: 末端绝对位姿
  std::vector<Pose> target_frame_poses{};
  // 模式 1: 末端相对位姿（按照大模型的定义，比较奇怪）
  std::vector<Pose> target_frame_poses_delta{};
  // 模式0与1：输入参考位置，用于校正IK多解情况
  std::vector<std::string> reference_frame_names{};
  std::vector<Pose> reference_frame_poses{};
  // 模式 2：末端速度（按照全局线速度与局部角速度）
  std::vector<Twist> target_frame_velocities{};
  // 模式3: 绝对关节角
  std::vector<double> target_joint_positions{};
  // 模式4: 相对关节角
  std::vector<double> target_joint_positions_delta{};
  // 模式5：关节角速度
  std::vector<double> target_joint_velocities{};
};
/// @struct RetargetInfoArray
/// @brief retarget info array
/// @details retarget info array related information
struct RetargetInfoArray {
  std::vector<RetargetInfo> retarget_infos{};
};

/// @struct TrackingTrajectory
/// @brief tracking trajectory
/// @details tracking trajectory related information
struct TrackingTrajectory {
  std::vector<RetargetInfoArray> retarget_groups_trajectory{};
  double trajectory_reference_time{1.0};
  std::vector<std::string> joint_names{};
  std::vector<double> joint_states{};
};

/// @enum PlanningGroup
/// @brief planning control groups
/// @details group ids used by motion planning targets
enum class PlanningGroup : uint8_t {
  HEAD_YAW = 0,
  HEAD_PITCH = 1,
  LEFT_ARM = 2,
  RIGHT_ARM = 3,
  LEFT_TOOL = 4,
  RIGHT_TOOL = 5,
  WAIST_LIFT = 6,
  WAIST_PITCH = 7,
  CHASSIS = 8,
  HEAD_ROLL = 9,
  WAIST = 10
};

/// @enum PlanningTargetType
/// @brief target type for motion planning
enum class PlanningTargetType : uint8_t { POSE = 0, JOINT = 1, PASSIVE = 2 };

/// @enum MotionPlanType
/// @brief motion plan type
enum class MotionPlanType : uint8_t {
  PLAN_JOINT_SPACE = 0,
  PLAN_CARTESIAN_SPACE = 1,
  INTERP_JOINT_SPACE = 2,
  INTERP_CARTESIAN_SPACE = 3
};

/// @enum TimeParam
/// @brief time parametrization mode for planning
enum class TimeParam : uint8_t { SCALED_TIME = 0, ACCURATE_TIME = 1 };

/// @enum PlanInputType
/// @brief source of planning request
enum class PlanInputType : uint8_t {
  INPUT_VR = 51,
  INPUT_MOCAP = 52,
  INPUT_HMI = 53,
  INPUT_GDK = 54
};

/// @enum PlanLogLevel
/// @brief log level for planning
enum class PlanLogLevel : uint8_t {
  VERBOSE = 0,
  DEBUG = 1,
  RELEASE = 2,
  NONE = 3
};

/// @struct PlanningTarget
/// @brief planning target for a single control group
struct PlanningTarget {
  uint8_t group_id{};     ///< control group id (see PlanningGroup)
  uint8_t target_type{};  ///< target type (see PlanningTargetType)

  // For POSE target
  std::string target_frame{};             ///< end-effector frame name
  std::string base_frame{};               ///< base frame used for pose control
  Pose target_pose{};                     ///< target pose
  std::vector<double> target_velocity{};  ///< optional target velocity for ee

  // For JOINT target
  std::vector<std::string> target_joint_names{};
  std::vector<double> target_joint_positions{};
  std::vector<double> target_joint_velocity{};
};

/// @struct MotionPlanReq
/// @brief motion plan request payload
struct MotionPlanReq {
  uint8_t input_type{static_cast<uint8_t>(PlanInputType::INPUT_GDK)};
  uint8_t type{static_cast<uint8_t>(MotionPlanType::INTERP_JOINT_SPACE)};
  std::vector<PlanningTarget> targets{};

  uint8_t time_parametization{static_cast<uint8_t>(TimeParam::SCALED_TIME)};
  double time{0.5};

  double timeout{10.0};
  uint64_t seed{0};
  std::string root_log_path{};
  uint8_t log_level{static_cast<uint8_t>(PlanLogLevel::RELEASE)};

  bool enable_env_collision{true};
  bool enable_self_collision{true};
  bool enable_com_check{false};

  std::string uuid{};  ///< request uuid (set by caller or will be filled)
};

/// @struct MotionControlMode
/// @brief motion control mode
/// @details motion control mode related information
struct MotionControlMode {
  // 控制来源（输入源）
  enum class InputSource : uint8_t {
    INPUT_AUTO = 0,     ///< 自动（系统/任务管理）
    INPUT_TELEOP = 1,   ///< 人工遥操作（手柄/VR/MoCap）
    INPUT_HMI = 2,      ///< 本体HMI/平板
    INPUT_END_BTN = 3,  ///< 末端按钮
    INPUT_VLA = 4,      ///< 大模型/VLA
    INPUT_RL = 5,       ///< 强化学习
    INPUT_GDK = 6       ///< SDK/外部API
  } input_source{InputSource::INPUT_GDK};

  // 控制目标（控制哪部分）
  enum class Target : uint8_t {
    TARGET_ARMS = 0,      ///< 双臂（若提供左右都有效的目标）
    TARGET_LEFT_ARM = 1,  ///< 左臂
    TARGET_RIGHT_ARM = 2  ///< 右臂
  } target{Target::TARGET_ARMS};

  // 控制模式
  enum class ControlMode : uint8_t {
    CTRL_AUTO_POS = 0,             ///< auto 位控（由上层决定细节）
    CTRL_JOINT_POSITION = 1,       ///< 关节位控（PD/轨迹）
    CTRL_CARTESIAN_IMPEDANCE = 2,  ///< 笛卡尔阻抗
    CTRL_JOINT_IMPEDANCE = 3,      ///< 关节阻抗
    CTRL_GRAVITY_COMP_TEACH = 4    ///< 拖拽示教（重力补偿/低刚度）
  } control_mode{ControlMode::CTRL_AUTO_POS};

  // 安全模式
  enum class SafeMode : uint8_t {
    SAFE_NORMAL = 0,   ///< 正常
    SAFE_REDUCED = 1,  ///< 降速/受限
    SAFE_STOP = 2      ///< 安全停
  } safe_mode{SafeMode::SAFE_NORMAL};

  uint8_t priority{10};  ///< 优先级（0-255，数值越大越高），可选字段，默认10
};

/// @struct LoadInfo
/// @brief load information
/// @details load information related information
struct LoadInfo {
  double mass;                              ///< 负载质量 (kg)
  std::array<double, 3> f_x_center_load{};  ///< 负载重心位置 (m)
  std::array<double, 9>
      load_inertia{};  ///< 负载惯性矩阵 (9个元素，3x3矩阵按行展开)
};

/// @struct SkillRequest
/// @brief taskflow skill request (user-facing struct)
struct SkillRequest {
  uint64_t timestamp_ns{0};  ///< stamp in ns; 0 if not provided
  std::string skill_name{};  ///< specific skill name (e.g., pick_rl_xxx)
  uint32_t command{
      0};  ///< 0 START, 1 CANCEL, 2 PAUSE, 3 RESUME, 4 SWITCH, 5 RESET
  std::string
      command_source{};       ///< request source (e.g., 'gdk', 'task_manager')
  std::string params_json{};  ///< extended params as JSON
  std::string uuid{};         ///< request UUID
  std::string detail{};       ///< extra detail text
  double timeout{0.0};  ///< time difference in seconds between receive time and
                        ///< get_last_skill_request() call
};

/// @struct SkillResponse
/// @brief taskflow skill response (user-facing struct)
struct SkillResponse {
  // header
  std::string frame_id{};    ///< optional frame id for header
  uint64_t timestamp_ns{0};  ///< stamp in ns; 0 means now
  // payload
  uint32_t result{0};    ///< 0 SUCCESS, 1 FAIL
  std::string uuid{};    ///< echoes request uuid
  std::string reason{};  ///< optional reason text
};

/// @struct SkillState
/// @brief taskflow skill state (user-facing struct)
struct SkillState {
  uint64_t timestamp_ns{0};  ///< stamp in ns; 0 means now
  std::string name{};        ///< skill name
  uint32_t state{0};         ///< 0 UNKNOWN, 1 RUNNING, 2 SUCCESS, 3 FAILURE
  uint32_t seq{0};           ///< executed sequence count
  std::string detail{};      ///< optional detail text
};

/// 用户友好轨迹请求（适配 a2d 传参形态）
struct A2DArmAction {
  std::string control_type{};  // ABS_POSE/DELTA_POSE/END_SPEED/ABS_JOINT/...
  std::vector<double>
      action_data{};  // 依据 control_type: 7(姿态) / 6(速度) / N(关节)
};

struct A2DHeadJointsAction {  // 适配 head/waist 两通道
  std::string control_type{};
  std::vector<double> action_data{};  // 长度2
};

struct A2DWaistJointsAction {  // 适配 head/waist 两通道
  std::string control_type{};
  std::vector<double> action_data{};  // 长度2
};

struct A2DEndEffectorAction {  // 左右各1通道
  std::string control_type{};
  std::vector<double> action_data{};  // 长度1: [value]
};

struct A2DTrajectoryAction {
  A2DArmAction left_arm{};
  A2DArmAction right_arm{};
  A2DHeadJointsAction head{};
  A2DWaistJointsAction waist{};
  A2DEndEffectorAction left_effector{};
  A2DEndEffectorAction right_effector{};
};

struct A2DTrajectoryRequest {
  std::string robot_link{"base_link"};
  double trajectory_reference_time{1.0};
  std::vector<A2DTrajectoryAction> actions{};
};

struct BatteryState {
  uint8_t battery_charging_status{0};
  float battery_output_voltage{0.0};
  float battery_output_current{0.0};
  float battery_charging_current{0.0};
  float battery_temperature{0.0};
  float battery_soc{0.0};
  uint8_t battery_soh{0};
  uint8_t battery_short_circuit_fault_state{0};
  uint8_t battery_open_circuit_fault_state{0};
  uint8_t battery_other_fault_state{0};
  float battery_outside_output_voltage{0.0};
  uint8_t battery_outside_connection{0};
  uint8_t battery_outside_open_circuit_fault_state{0};
  uint8_t battery_switch_state{0};
  uint8_t battery_unlock_state{0};
  uint8_t battery_input_fault_state{0};
  uint8_t battery_charging_mos_switch_state{0};
};

struct ChassisPowerState {
  uint8_t battery_main_power_switch_state{0};
  uint8_t emergency_stop_pedal_state{0};
  uint8_t battery_main_power_switch_fault_state{0};
  uint8_t emergency_stop_pedal_fault_state{0};
  uint8_t chassis_power_board_state{0};
  uint8_t chassis_left_traction_motor_power_state{0};
  uint8_t chassis_right_traction_motor_power_state{0};
  uint8_t chassis_left_steering_motor_power_state{0};
  uint8_t chassis_right_steering_motor_power_state{0};
  uint8_t chassis_lidar1_power_state{0};
  uint8_t chassis_lidar2_power_state{0};
  uint8_t chassis_ultrasonic_radar_power_state{0};
  uint8_t chassis_tof_camera_power_state{0};
  uint8_t chassis_ethernet_switch_power_state{0};
  uint8_t chassis_external_power_output_state{0};
  uint8_t battery_main_power_output_switch_state{0};
  std::vector<BatteryState> battery_states{};
  uint8_t charge_plug_insert_state{0};
  float charge_plug_input_voltage{0.0};
  float charge_plug_input_current{0.0};
  uint8_t charge_plug_input_short_circuit_fault_state{0};
  uint8_t charge_plug_input_open_circuit_fault_state{0};
  uint8_t chassis_led_strip_power_state{0};
  float chassis_power_board_temperature{0.0};
  uint8_t power_48v_bus_power_on_fault_state{0};
  uint8_t power_poe_bus_power_on_fault_state{0};
  uint8_t chassis_board_12v_output_fault_state{0};
  uint8_t chassis_board_5v_output_fault_state{0};
  uint32_t chassis_power_board_fault_state{0};
  uint64_t timestamp{0};
};

struct ChestPowerState {
  uint8_t power_onoff_req{0};
  uint8_t emergency_stop_button_req{0};
  uint8_t power_switch_fault_state{0};
  uint8_t emergency_stop_button_fault_state{0};
  uint8_t power_full_low_req{0};
  uint8_t chest_power_board_power_state{0};
  uint8_t domain_controller_power_state{0};
  uint8_t head_interactive_board_power_state{0};
  uint8_t curved_screen_power_state{0};
  uint8_t head_yaw_motor_power_state{0};
  uint8_t head_pitch_motor_power_state{0};
  uint8_t head_roll_motor_power_state{0};
  uint8_t waist_yaw_motor_power_state{0};
  uint8_t head_motor_short_circuit_fault_state{0};
  uint8_t waist_pitch_motor_power_state{0};
  uint8_t leg_bending1_motor_power_state{0};
  uint8_t leg_bending2_motor_power_state{0};
  uint8_t leg_bending3_motor_power_state{0};
  uint8_t waist_motor_short_circuit_fault_state{0};
  uint8_t left_arm_power_state{0};
  uint8_t left_arm_motor_short_circuit_fault_state{0};
  uint8_t left_arm_brake_enable_state{0};
  uint8_t right_arm_power_state{0};
  uint8_t right_arm_motor_short_circuit_fault_state{0};
  uint8_t right_arm_brake_enable_state{0};
  uint8_t fan_power_state{0};
  uint8_t chest_power_board_fan_fault_state{0};
  uint8_t body_fan1_fault_state{0};
  uint8_t body_fan2_fault_state{0};
  uint8_t body_fan3_fault_state{0};
  uint8_t body_fan4_fault_state{0};
  uint8_t upper_body_led_strip_power_state{0};
  uint8_t poe_power_state{0};
  uint8_t ipad_power_state{0};
  uint8_t chest_reserved_lidar_power_state{0};
  float chest_power_board_temperature{0.0};
  uint32_t chest_power_board_fault_state{0};
  uint64_t timestamp{0};
};

enum class Language {
  kLanguageChinese = 0,
  kLanguageEnglish = 1,
};

enum class CallRequest {
  kCallConnectStart = 1,
  kCallConnectFinish = 2,
};

struct VoiceSettings {
  uint32_t volume{0};
  float speech_rate{0.0};
  std::string voice_tone{};
  bool is_curr_setting{false};
};

struct VoiceFuncStatus {
  uint32_t func_status{0};
  uint32_t wakeup_status{0};
  std::string requester{};
  bool wakeup_enabled{false};
  bool display_enabled{false};
  bool audio_enabled{false};
  VoiceSettings en_settings{};
  VoiceSettings cn_settings{};

  uint64_t timestamp{0};
};

}  // namespace gdk
}  // namespace agibot
