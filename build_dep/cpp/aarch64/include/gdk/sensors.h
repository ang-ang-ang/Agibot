#pragma once

#include <map>
#include <variant>

#include "common/types.h"

namespace agibot {
namespace gdk {

class CameraImpl;
class CameraSimImpl;

/// @class Camera
/// @brief get camera related data and information
/// @details provide camera related functions
class Camera {
 public:
  Camera();
  ~Camera();

  /// @brief get latest image by camera name
  /// @param camera_type camera type, input parameter
  /// @param timeout_ms timeout in milliseconds, input parameter
  /// @param image image, output parameter
  /// @return GDKRes, success or error
  GDKRes GetLatestImage(const CameraType& camera_type, const float timeout_ms,
                        std::shared_ptr<Image>& image);

  /// @brief get nearest image by timestamp_ns, before or after
  /// @param camera_type camera type, input parameter
  /// @param timestamp_ns timestamp in nanoseconds, input parameter
  /// @param timeout_ms timeout in milliseconds, input parameter
  /// @param image image, output parameter
  /// @return GDKRes, success or error
  GDKRes GetNearestImage(const CameraType& camera_type,
                         const uint64_t timestamp_ns, const float timeout_ms,
                         std::shared_ptr<Image>& image);

  /// @brief get image width and height
  /// @param camera_type camera type, input parameter
  /// @param shape image shape, output parameter
  /// @return GDKRes, success or error
  GDKRes GetImageShape(const CameraType& camera_type,
                       std::tuple<int, int>& shape);

  /// @brief get image fps
  /// @param camera_type camera type, input parameter
  /// @param fps image fps, output parameter
  /// @return GDKRes, success or error
  GDKRes GetImageFps(const CameraType& camera_type, float& fps);

  /// @brief get image latency
  /// @param camera_type camera type, input parameter
  /// @param window_seconds window seconds, input parameter
  /// @param latency image latency, output parameter
  /// @return GDKRes, success or error
  GDKRes GetImageLatency(const CameraType& camera_type, float window_seconds,
                         LatencyStats& latency);

  /// @brief get camera intrinsic
  /// @param camera_type camera type, input parameter
  /// @param intrinsic camera intrinsic, output parameter
  /// @return GDKRes, success or error
  GDKRes GetCameraIntrinsic(const CameraType& camera_type,
                            CameraIntrinsic& intrinsic);

  /// @brief request camera config
  /// @param cam_conf_path camera config path, input parameter
  /// @return GDKRes, success or error
  GDKRes SetDevCameraConfig(const std::string& cam_conf_path);

  /// @brief close camera dds
  /// @return GDKRes, success or error
  GDKRes CloseCamera();

 private:
  GDKRes Init();

  std::variant<std::monostate, std::unique_ptr<CameraImpl>,
               std::unique_ptr<CameraSimImpl>>
      impl_;
};

class LidarImpl;

/// @class Lidar
/// @brief get lidar related data and information
/// @details provide lidar related functions
class Lidar {
 public:
  Lidar();
  ~Lidar();

  /// @brief get latest point cloud
  /// @param lidar_type lidar type, input parameter
  /// @param timeout_ms timeout in milliseconds, input parameter
  /// @param pointcloud point cloud, output parameter
  /// @return GDKRes, success or error
  GDKRes GetLatestPointCloud(const LidarType& lidar_type,
                             const float timeout_ms,
                             std::shared_ptr<PointCloud>& pointcloud);

  /// @brief get nearest point cloud
  /// @param lidar_type lidar type, input parameter
  /// @param timestamp_ns timestamp in nanoseconds, input parameter
  /// @param timeout_ms timeout in milliseconds, input parameter
  /// @param pointcloud point cloud, output parameter
  /// @return GDKRes, success or error
  GDKRes GetNearestPointCloud(const LidarType& lidar_type,
                              const uint64_t timestamp_ns,
                              const float timeout_ms,
                              std::shared_ptr<PointCloud>& pointcloud);

  /// @brief get lidar fps, not implemented
  /// @param lidar_type lidar type, input parameter
  /// @param fps lidar fps, output parameter
  /// @return GDKRes, success or error
  GDKRes GetLidarFps(const LidarType& lidar_type, float& fps);

  /// @brief get lidar latency, not implemented
  /// @param lidar_type lidar type, input parameter
  /// @param window_seconds window seconds, input parameter
  /// @param latency lidar latency, output parameter
  /// @return GDKRes, success or error
  GDKRes GetLidarLatency(const LidarType& lidar_type, float window_seconds,
                         LatencyStats& latency);

  /// @brief close lidar dds
  /// @return GDKRes, success or error
  GDKRes CloseLidar();

 private:
  GDKRes Init();

  std::unique_ptr<LidarImpl> impl_;
};

class ImuImpl;

/// @class Imu
/// @brief get imu related data and information
/// @details provide imu related functions
class Imu {
 public:
  Imu();
  ~Imu();

  /// @brief get latest imu
  /// @param imu_type imu type, input parameter
  /// @param timeout_ms timeout in milliseconds, input parameter
  /// @param imu imu data, output parameter
  /// @return GDKRes, success or error
  GDKRes GetLatestImu(const ImuType& imu_type, const float timeout_ms,
                      std::shared_ptr<ImuData>& imu);

  /// @brief get nearest imu
  /// @param imu_type imu type, input parameter
  /// @param timestamp_ns timestamp in nanoseconds, input parameter
  /// @param timeout_ms timeout in milliseconds, input parameter
  /// @param imu imu data, output parameter
  /// @return GDKRes, success or error
  GDKRes GetNearestImu(const ImuType& imu_type, const uint64_t timestamp_ns,
                       const float timeout_ms, std::shared_ptr<ImuData>& imu);

  /// @brief get imu fps, not implemented
  /// @param imu_type imu type, input parameter
  /// @param fps imu fps, output parameter
  /// @return GDKRes, success or error
  GDKRes GetImuFps(const ImuType& imu_type, float& fps);

  /// @brief get imu latency, not implemented
  /// @param imu_type imu type, input parameter
  /// @param window_seconds window seconds, input parameter
  /// @param latency imu latency, output parameter
  /// @return GDKRes, success or error
  GDKRes GetImuLatency(const ImuType& imu_type, float window_seconds,
                       LatencyStats& latency);

  /// @brief close imu dds
  /// @return GDKRes, success or error
  GDKRes CloseImu();

 private:
  GDKRes Init();

  std::unique_ptr<ImuImpl> impl_;
};

class UltrasonicRadarsImpl;

/// @class UltrasonicRadars
/// @brief get ultrasonic radars related data and information
/// @details provide ultrasonic radars related functions
class UltrasonicRadar {
 public:
  UltrasonicRadar();
  ~UltrasonicRadar();

  /// @brief get latest ultrasonic radars
  /// @return GDKRes, success or error
  GDKRes GetLatestUltrasonicRadar(
      std::shared_ptr<UltrasonicRadars>& ultrasonic_radar);

  /// @brief get nearest ultrasonic radars
  /// @param timestamp_ns timestamp in nanoseconds, input parameter
  /// @return GDKRes, success or error
  GDKRes GetNearestUltrasonicRadar(
      const uint64_t timestamp_ns,
      std::shared_ptr<UltrasonicRadars>& ultrasonic_radar);

  /// @brief get ultrasonic radars fps
  /// @return GDKRes, success or error
  GDKRes GetUltrasonicRadarFps(float& fps);

  /// @brief get ultrasonic radars latency
  /// @param window_seconds window seconds, input parameter
  /// @return GDKRes, success or error
  GDKRes GetUltrasonicRadarLatency(float window_seconds, LatencyStats& latency);

  /// @brief close ultrasonic radars
  /// @return GDKRes, success or error
  GDKRes Close();

 private:
  GDKRes Init();
  std::unique_ptr<UltrasonicRadarsImpl> impl_;
};

}  // namespace gdk
}  // namespace agibot