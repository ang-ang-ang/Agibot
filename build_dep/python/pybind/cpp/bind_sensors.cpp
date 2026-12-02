#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include <iostream>

#include "gdk/gdk.h"

namespace py = pybind11;

void bind_camera(py::module& m) {
  py::class_<agibot::gdk::Camera>(m, "Camera")
      .def(py::init<>())
      .def("get_latest_image",
           [](agibot::gdk::Camera& self,
              const agibot::gdk::CameraType& camera_type, float timeout_ms) {
             std::shared_ptr<agibot::gdk::Image> image =
                 std::make_shared<agibot::gdk::Image>();
             auto res = self.GetLatestImage(camera_type, timeout_ms, image);
             if (res == agibot::gdk::GDKRes::kSuccess) {
               return image;
             } else {
               throw std::runtime_error("Failed to get latest image");
             }
           })
      .def("get_nearest_image",
           [](agibot::gdk::Camera& self,
              const agibot::gdk::CameraType& camera_type, uint64_t timestamp_ns,
              float timeout_ms) {
             std::shared_ptr<agibot::gdk::Image> image =
                 std::make_shared<agibot::gdk::Image>();
             auto res = self.GetNearestImage(camera_type, timestamp_ns,
                                             timeout_ms, image);
             if (res == agibot::gdk::GDKRes::kSuccess) {
               return image;
             } else {
               throw std::runtime_error("Failed to get nearest image");
             }
           })
      .def("get_image_shape",
           [](agibot::gdk::Camera& self,
              const agibot::gdk::CameraType& camera_type) {
             std::tuple<int, int> shape;
             auto res = self.GetImageShape(camera_type, shape);
             if (res == agibot::gdk::GDKRes::kSuccess) {
               return shape;
             } else {
               throw std::runtime_error("Failed to get image shape");
             }
           })
      .def("get_image_fps",
           [](agibot::gdk::Camera& self,
              const agibot::gdk::CameraType& camera_type) {
             float fps;
             auto res = self.GetImageFps(camera_type, fps);
             if (res == agibot::gdk::GDKRes::kSuccess) {
               return fps;
             } else {
               throw std::runtime_error("Failed to get fps");
             }
           })
      .def(
          "get_image_latency",
          [](agibot::gdk::Camera& self,
             const agibot::gdk::CameraType& camera_type, float window_seconds) {
            agibot::gdk::LatencyStats latency;
            auto res =
                self.GetImageLatency(camera_type, window_seconds, latency);
            if (res == agibot::gdk::GDKRes::kSuccess) {
              return latency;
            } else {
              throw std::runtime_error("Failed to get image latency");
            }
          })
      .def("get_camera_intrinsic",
           [](agibot::gdk::Camera& self,
              const agibot::gdk::CameraType& camera_type) {
             agibot::gdk::CameraIntrinsic intrinsic;
             auto res = self.GetCameraIntrinsic(camera_type, intrinsic);
             if (res == agibot::gdk::GDKRes::kSuccess) {
               return intrinsic;
             } else {
               throw std::runtime_error("Failed to get camera intrinsic");
             }
           })
      .def("set_dev_camera_config",
           [](agibot::gdk::Camera& self, const std::string& cam_conf_path) {
             auto res = self.SetDevCameraConfig(cam_conf_path);
             if (res == agibot::gdk::GDKRes::kSuccess) {
               return;
             } else {
               throw std::runtime_error("Failed to set dev camera config");
             }
           })
      .def("close_camera", &agibot::gdk::Camera::CloseCamera);
}

void bind_lidar(py::module& m) {
  py::class_<agibot::gdk::Lidar>(m, "Lidar")
      .def(py::init<>())
      .def("get_latest_pointcloud",
           [](agibot::gdk::Lidar& self,
              const agibot::gdk::LidarType& lidar_type, float timeout_ms) {
             std::shared_ptr<agibot::gdk::PointCloud> pointcloud =
                 std::make_shared<agibot::gdk::PointCloud>();
             auto res =
                 self.GetLatestPointCloud(lidar_type, timeout_ms, pointcloud);
             if (res == agibot::gdk::GDKRes::kSuccess) {
               return pointcloud;
             } else {
               throw std::runtime_error("Failed to get latest pointcloud");
             }
           })
      .def(
          "get_nearest_pointcloud",
          [](agibot::gdk::Lidar& self, const agibot::gdk::LidarType& lidar_type,
             uint64_t timestamp_ns, float timeout_ms) {
            std::shared_ptr<agibot::gdk::PointCloud> pointcloud =
                std::make_shared<agibot::gdk::PointCloud>();
            auto res = self.GetNearestPointCloud(lidar_type, timestamp_ns,
                                                 timeout_ms, pointcloud);
            if (res == agibot::gdk::GDKRes::kSuccess) {
              return pointcloud;
            } else {
              throw std::runtime_error("Failed to get nearest pointcloud");
            }
          })
      .def("get_lidar_latency",
           [](agibot::gdk::Lidar& self,
              const agibot::gdk::LidarType& lidar_type, float window_seconds) {
             agibot::gdk::LatencyStats latency;
             auto res =
                 self.GetLidarLatency(lidar_type, window_seconds, latency);
             if (res == agibot::gdk::GDKRes::kSuccess) {
               return latency;
             } else {
               throw std::runtime_error("Failed to get lidar latency");
             }
           })
      .def("get_lidar_fps",
           [](agibot::gdk::Lidar& self,
              const agibot::gdk::LidarType& lidar_type) {
             float fps;
             auto res = self.GetLidarFps(lidar_type, fps);
             if (res == agibot::gdk::GDKRes::kSuccess) {
               return fps;
             } else {
               throw std::runtime_error("Failed to get lidar fps");
             }
           })
      .def("close_lidar", &agibot::gdk::Lidar::CloseLidar);
}

void bind_imu(py::module& m) {
  py::class_<agibot::gdk::Imu>(m, "Imu")
      .def(py::init<>())
      .def("get_latest_imu",
           [](agibot::gdk::Imu& self, const agibot::gdk::ImuType& imu_type,
              float timeout_ms) {
             std::shared_ptr<agibot::gdk::ImuData> imu_data =
                 std::make_shared<agibot::gdk::ImuData>();
             auto res = self.GetLatestImu(imu_type, timeout_ms, imu_data);
             if (res == agibot::gdk::GDKRes::kSuccess) {
               return imu_data;
             } else {
               throw std::runtime_error("Failed to get latest imu");
             }
           })
      .def("get_nearest_imu",
           [](agibot::gdk::Imu& self, const agibot::gdk::ImuType& imu_type,
              uint64_t timestamp_ns, float timeout_ms) {
             std::shared_ptr<agibot::gdk::ImuData> imu_data =
                 std::make_shared<agibot::gdk::ImuData>();
             auto res = self.GetNearestImu(imu_type, timestamp_ns, timeout_ms,
                                           imu_data);
             if (res == agibot::gdk::GDKRes::kSuccess) {
               return imu_data;
             } else {
               throw std::runtime_error("Failed to get nearest imu");
             }
           })
      .def("get_imu_latency",
           [](agibot::gdk::Imu& self, const agibot::gdk::ImuType& imu_type,
              float window_seconds) {
             agibot::gdk::LatencyStats latency;
             auto res = self.GetImuLatency(imu_type, window_seconds, latency);
             if (res == agibot::gdk::GDKRes::kSuccess) {
               return latency;
             } else {
               throw std::runtime_error("Failed to get imu latency");
             }
           })
      .def("get_imu_fps",
           [](agibot::gdk::Imu& self, const agibot::gdk::ImuType& imu_type) {
             float fps;
             auto res = self.GetImuFps(imu_type, fps);
             if (res == agibot::gdk::GDKRes::kSuccess) {
               return fps;
             } else {
               throw std::runtime_error("Failed to get imu fps");
             }
           })
      .def("close_imu", &agibot::gdk::Imu::CloseImu);
}

void bind_ultrasonic_radars(py::module& m) {
  py::class_<agibot::gdk::UltrasonicRadar>(m, "UltrasonicRadar")
      .def(py::init<>())
      .def(
          "get_latest_ultrasonic_radar",
          [](agibot::gdk::UltrasonicRadar& self) {
            std::shared_ptr<agibot::gdk::UltrasonicRadars> ultrasonic_radars =
                std::make_shared<agibot::gdk::UltrasonicRadars>();
            auto res = self.GetLatestUltrasonicRadar(ultrasonic_radars);
            if (res == agibot::gdk::GDKRes::kSuccess) {
              py::dict ultrasonic_radars_dict;
              ultrasonic_radars_dict["timestamp_ns"] =
                  ultrasonic_radars->timestamp_ns;
              py::list ultrasonic_radars_list;
              for (const auto& ultrasonic_radar :
                   ultrasonic_radars->ultrasonic_radar_datas) {
                py::dict ultrasonic_radar_dict;
                ultrasonic_radar_dict["id"] = 
                    ultrasonic_radar.id;
                ultrasonic_radar_dict["distance_mm"] =
                    ultrasonic_radar.distance_mm;
                ultrasonic_radar_dict["fault_state"] =
                    ultrasonic_radar.fault_state;
                ultrasonic_radars_list.append(ultrasonic_radar_dict);
              }
              ultrasonic_radars_dict["ultrasonic_radar_datas"] =
                  ultrasonic_radars_list;
              return ultrasonic_radars_dict;
            } else {
              throw std::runtime_error("Failed to get latest ultrasonic radar");
            }
          })
      .def("get_nearest_ultrasonic_radar",
           [](agibot::gdk::UltrasonicRadar& self, uint64_t timestamp_ns) {
             std::shared_ptr<agibot::gdk::UltrasonicRadars> ultrasonic_radars =
                 std::make_shared<agibot::gdk::UltrasonicRadars>();
             auto res = self.GetNearestUltrasonicRadar(timestamp_ns,
                                                       ultrasonic_radars);
             if (res == agibot::gdk::GDKRes::kSuccess) {
               py::dict ultrasonic_radars_dict;
               ultrasonic_radars_dict["timestamp_ns"] =
                   ultrasonic_radars->timestamp_ns;
               py::list ultrasonic_radars_list;
               for (const auto& ultrasonic_radar :
                    ultrasonic_radars->ultrasonic_radar_datas) {
                 py::dict ultrasonic_radar_dict;
                 ultrasonic_radar_dict["distance_mm"] =
                     ultrasonic_radar.distance_mm;
                 ultrasonic_radar_dict["fault_state"] =
                     ultrasonic_radar.fault_state;
                 ultrasonic_radars_list.append(ultrasonic_radar_dict);
               }
               ultrasonic_radars_dict["ultrasonic_radar_datas"] =
                   ultrasonic_radars_list;
               return ultrasonic_radars_dict;
             } else {
               throw std::runtime_error(
                   "Failed to get nearest ultrasonic radar");
             }
           })
      .def("get_ultrasonic_radar_fps",
           [](agibot::gdk::UltrasonicRadar& self) {
             float fps;
             auto res = self.GetUltrasonicRadarFps(fps);
             if (res == agibot::gdk::GDKRes::kSuccess) {
               return fps;
             } else {
               throw std::runtime_error("Failed to get ultrasonic radar fps");
             }
           })
      .def("get_ultrasonic_radar_latency",
           [](agibot::gdk::UltrasonicRadar& self, float window_seconds) {
             agibot::gdk::LatencyStats latency;
             auto res = self.GetUltrasonicRadarLatency(window_seconds, latency);
             if (res == agibot::gdk::GDKRes::kSuccess) {
               return latency;
             } else {
               throw std::runtime_error(
                   "Failed to get ultrasonic radar latency");
             }
           })
      .def("close_ultrasonic_radar", &agibot::gdk::UltrasonicRadar::Close);
}