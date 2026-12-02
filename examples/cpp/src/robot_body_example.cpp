#include "gdk/gdk.h"
#include <iostream>
#include <chrono>
#include <thread>

int main()
{
    agibot::gdk::Robot robot;
    std::cout << "Robot body init" << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(1));

    agibot::gdk::JointStates body_joint_state;
    if (robot.GetJointStates(body_joint_state) != agibot::gdk::GDKRes::kSuccess) {
        std::cout << "Failed to get body joint state" << std::endl;
    } else {
        for (auto &item : body_joint_state.states) {
            std::cout << "Body joint state: " << item.name << " " << item.position << std::endl;
        }
    }
    agibot::gdk::WholeBodyStatus whole_body_status;
    if (robot.GetWholeBodyStatus(whole_body_status) != agibot::gdk::GDKRes::kSuccess) {
        std::cout << "Failed to get whole body status" << std::endl;
    } else {
        std::cout << "right_arm_error: " << whole_body_status.right_arm_error << std::endl;
        std::cout << "left_arm_error: " << whole_body_status.left_arm_error << std::endl;
        std::cout << "right_arm_control: " << whole_body_status.right_arm_control << std::endl;
        std::cout << "left_arm_control: " << whole_body_status.left_arm_control << std::endl;
        std::cout << "right_arm_estop: " << whole_body_status.right_arm_estop << std::endl;
        std::cout << "left_arm_estop: " << whole_body_status.left_arm_estop << std::endl;
        std::cout << "right_end_error: " << whole_body_status.right_end_error << std::endl;
        std::cout << "left_end_error: " << whole_body_status.left_end_error << std::endl;
        std::cout << "waist_error: " << whole_body_status.waist_error << std::endl;
        std::cout << "neck_error: " << whole_body_status.neck_error << std::endl;
        std::cout << "lift_error: " << whole_body_status.lift_error << std::endl;
        std::cout << "chassis_error: " << whole_body_status.chassis_error << std::endl;
        std::cout << "timestamp: " << whole_body_status.timestamp << std::endl;
        std::cout << "Whole body status: " << whole_body_status.left_end_model<< " " << whole_body_status.right_end_model << std::endl;
    }
    agibot::gdk::DualEndState end_state;
    agibot::gdk::GDKRes result = robot.GetEndState(end_state);

    if (result == agibot::gdk::GDKRes::kSuccess) {
        std::cout << "末端执行器状态信息:" << std::endl;

        // 左末端执行器状态
        std::cout << "左末端执行器:" << std::endl;
        std::cout << "  控制状态: " << (end_state.left_end_state.controlled ? "是" : "否") << std::endl;
        std::cout << "  类型: " << end_state.left_end_state.type << std::endl;
        std::cout << "  关节数量: " << end_state.left_end_state.end_states.size() << std::endl;

        for (const auto& motor_state : end_state.left_end_state.end_states) {
            std::cout << "  电机ID: " << motor_state.id
                      << ", 位置: " << motor_state.position
                      << ", 速度: " << motor_state.velocity
                      << ", 电流: " << motor_state.current
                      << ", 温度: " << motor_state.temperature
                      << ", 错误码: " << motor_state.err_code << std::endl;
        }

        // 右末端执行器状态
        std::cout << "右末端执行器:" << std::endl;
        std::cout << "  控制状态: " << (end_state.right_end_state.controlled ? "是" : "否") << std::endl;
        std::cout << "  类型: " << end_state.right_end_state.type << std::endl;
        std::cout << "  关节数量: " << end_state.right_end_state.end_states.size() << std::endl;

        for (const auto& motor_state : end_state.right_end_state.end_states) {
            std::cout << "  电机ID: " << motor_state.id
                      << ", 位置: " << motor_state.position
                      << ", 速度: " << motor_state.velocity
                      << ", 电流: " << motor_state.current
                      << ", 温度: " << motor_state.temperature
                      << ", 错误码: " << motor_state.err_code << std::endl;
        }
    } else {
        std::cout << "获取末端执行器状态失败" << std::endl;
    }
    agibot::gdk::JointStates move_joint_state;
    move_joint_state.nums = 2;
    move_joint_state.states.resize(2);
    move_joint_state.states[0].name = "left_gripper_joint1";
    move_joint_state.states[0].position = 0.0;
    move_joint_state.states[1].name = "right_gripper_joint1";
    move_joint_state.states[1].position = 0.0;
    if (robot.MoveEEPos(move_joint_state) != agibot::gdk::GDKRes::kSuccess) {
        std::cout << "Failed to direct move" << std::endl;
    } else {
        std::cout << "Direct move success" << std::endl;   
    }
    return 0;
}