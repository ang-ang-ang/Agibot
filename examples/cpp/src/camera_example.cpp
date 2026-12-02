#include <iostream>
#include <map>
#include <string>
#include <thread>

#include "gdk/gdk.h"

void printUsage(const char* program_name) {
  std::cout << "用法: " << program_name << " [相机类型]" << std::endl;
  std::cout << "相机类型选项:" << std::endl;
  std::cout << "  hand_left_color    - 左手相机 (默认)" << std::endl;
  std::cout << "  hand_right_color   - 右手相机" << std::endl;
  std::cout << "  head_left_fisheye    - 头部左鱼眼相机" << std::endl;
  std::cout << "  head_right_fisheye   - 头部右鱼眼相机" << std::endl;
  std::cout << "  head_back_fisheye    - 头部后鱼眼相机" << std::endl;
  std::cout << "  head_stereo_left     - 头部立体左相机" << std::endl;
  std::cout << "  head_stereo_right    - 头部立体右相机" << std::endl;
  std::cout << "  head_color           - 头部彩色相机" << std::endl;
  std::cout << "  head_depth           - 头部深度相机" << std::endl;
}

agibot::gdk::CameraType parseCameraType(const std::string& camera_str) {
  static const std::map<std::string, agibot::gdk::CameraType> camera_map = {
      {"hand_left_color", agibot::gdk::CameraType::kHandLeftColor},
      {"hand_right_color", agibot::gdk::CameraType::kHandRightColor},
      {"head_left_fisheye", agibot::gdk::CameraType::kHeadLeftFisheye},
      {"head_right_fisheye", agibot::gdk::CameraType::kHeadRightFisheye},
      {"head_back_fisheye", agibot::gdk::CameraType::kHeadBackFisheye},
      {"head_stereo_left", agibot::gdk::CameraType::kHeadStereoLeft},
      {"head_stereo_right", agibot::gdk::CameraType::kHeadStereoRight},
      {"head_color", agibot::gdk::CameraType::kHeadColor},
      {"head_depth", agibot::gdk::CameraType::kHeadDepth}};

  auto it = camera_map.find(camera_str);
  if (it != camera_map.end()) {
    return it->second;
  }

  // 如果找不到匹配的类型，返回默认值
  std::cout << "警告: 未知的相机类型 '" << camera_str
            << "', 使用默认值 'hand_left'" << std::endl;
  return agibot::gdk::CameraType::kHandLeftColor;
}

int main(int argc, char* argv[]) {
  // 默认相机类型
  std::string camera_type_str = "hand_left_color";

  // 解析命令行参数
  if (argc > 1) {
    if (std::string(argv[1]) == "--help" || std::string(argv[1]) == "-h") {
      printUsage(argv[0]);
      return 0;
    }
    camera_type_str = argv[1];
  }

  agibot::gdk::CameraType camera_type = parseCameraType(camera_type_str);

  agibot::gdk::Camera gdk_camera;
  std::cout << "相机初始化完成，使用相机类型: " << camera_type_str << std::endl;

  std::this_thread::sleep_for(std::chrono::seconds(1));

  std::shared_ptr<agibot::gdk::Image> latest_image =
      std::make_shared<agibot::gdk::Image>();

  if (gdk_camera.GetLatestImage(camera_type, 500, latest_image) !=
      agibot::gdk::GDKRes::kSuccess) {
    std::cout << "Failed to get latest image" << std::endl;
  } else {
    std::cout << "Image shape: " << latest_image->width << "x"
              << latest_image->height << std::endl;
  }
  std::shared_ptr<agibot::gdk::Image> nearest_image =
      std::make_shared<agibot::gdk::Image>();

  if (gdk_camera.GetNearestImage(camera_type, 0, 2000.0, nearest_image) !=
      agibot::gdk::GDKRes::kSuccess) {
    std::cout << "GetNearestImage failed" << std::endl;
    return -1;
  } else {
    std::cout << "Image shape: " << nearest_image->width << " x "
              << nearest_image->height << std::endl;
  }

  std::tuple<int, int> shape;
  if (gdk_camera.GetImageShape(camera_type, shape) !=
      agibot::gdk::GDKRes::kSuccess) {
    std::cout << "Failed to get image shape" << std::endl;
  } else {
    std::cout << "Image shape: " << std::get<0>(shape) << "x"
              << std::get<1>(shape) << std::endl;
  }

  agibot::gdk::LatencyStats latency;
  if (gdk_camera.GetImageLatency(camera_type, 1.0, latency) !=
      agibot::gdk::GDKRes::kSuccess) {
    std::cout << "Failed to get image latency" << std::endl;
  } else {
    std::cout << "Image latency: " << latency.max_latency_ms << "ms"
              << std::endl;
  }
  float fps;
  if (gdk_camera.GetImageFps(camera_type, fps) !=
      agibot::gdk::GDKRes::kSuccess) {
    std::cout << "Failed to get image fps" << std::endl;
  } else {
    std::cout << "Image fps: " << fps << std::endl;
  }
  return 0;
}