cmake_minimum_required(VERSION 3.8)
project(camera_example)


if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 17)
endif()
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(OpenCV REQUIRED)
find_package(cv_bridge REQUIRED)
find_package(ament_index_cpp REQUIRED)


add_executable(camera_example src/camera_example.cpp)

ament_target_dependencies(camera_example
  rclcpp
  sensor_msgs
  ament_index_cpp
  OpenCV
  cv_bridge
)

install(TARGETS camera_example
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()