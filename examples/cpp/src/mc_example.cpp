#include <csignal>
#include "gdk/gdk.h"
#include <iostream>
#include <chrono>
#include <thread>
#include <random>
#include <sstream>
#include <vector>

void signal_handler(int signum) {
    std::cout << "Interrupt signal (" << signum << ") received.\n";
    exit(signum);
}
int main(int argc, char* argv[]) {
    agibot::gdk::Robot robot;
    agibot::gdk::GDKInit();
    std::cout << "robot init" << std::endl;

    std::this_thread::sleep_for(std::chrono::seconds(1));
    if (argc < 3 || argc % 2 == 0) {
        std::cout << "用法: " << argv[0] << " joint_name1 pos1 [joint_name2 pos2 ...]" << std::endl;
        return 1;
    }
    agibot::gdk::MotionControlStatus status;
    robot.GetMotionControlStatus(status);

    std::cout << "mode: " << int(status.mode) << std::endl;
    for (auto& frame_name : status.frame_names) {
        std::cout << "frame_name: " << frame_name << std::endl;
    }
    for (auto& frame_pose : status.frame_poses) {
        std::cout << "frame_pose: x: " << frame_pose.position.x << " y: " << frame_pose.position.y << " z: " << frame_pose.position.z << std::endl;
        std::cout << "frame_orientation: x: " << frame_pose.orientation.x << " y: " << frame_pose.orientation.y << " z: " << frame_pose.orientation.z << " w: " << frame_pose.orientation.w << std::endl;
    }
    for (auto& collision_pair_1 : status.collision_pairs_1) {
        std::cout << "collision_pair_1: " << collision_pair_1 << std::endl;
    }
      for (auto& collision_pair_2 : status.collision_pairs_2) {
          std::cout << "collision_pair_2: " << collision_pair_2 << std::endl;
      }
      std::cout << "error_code: " << int(status.error_code) << std::endl;
      std::cout << "error_msg: " << status.error_msg << std::endl;

      agibot::gdk::JointControlReq joint_control;
      joint_control.life_time = 5.0;

      for (int i = 1; i + 1 < argc; i += 2) {
          std::string joint_name = argv[i];
          double joint_pos = std::stod(argv[i + 1]);
          joint_control.joint_names.push_back(joint_name);
          joint_control.joint_positions.push_back(joint_pos);
      }

      joint_control.joint_velocities = {0.3}; 
      robot.JointControl(joint_control);

      std::cout << "已发送关节控制指令 "  << std::endl;

      return 0;
  }