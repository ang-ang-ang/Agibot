cmake_minimum_required(VERSION 3.8)
project(gdk_example)


if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 17)
endif()
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(nlohmann_json REQUIRED)
find_package(ament_index_cpp REQUIRED)
find_package(genie_msgs REQUIRED)

add_executable(control_example src/control_example.cpp)
add_executable(key_listen src/key_listen.cpp)
ament_target_dependencies(control_example
  rclcpp
  std_msgs
  nlohmann_json
  ament_index_cpp
  genie_msgs
)
ament_target_dependencies(key_listen
  rclcpp
  std_msgs
  ament_index_cpp
)
install(TARGETS control_example key_listen
  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY saved_commands
  DESTINATION share/${PROJECT_NAME}
)

install(DIRECTORY launch
  DESTINATION share/${PROJECT_NAME}
)

ament_package()