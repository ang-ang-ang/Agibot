#include "gdk/gdk.h"
#include <iostream>

using namespace agibot::gdk;

int main() {
    // 创建Robot实例
    Robot robot;
    
    // 示例1: 切换到关节位控模式（使用默认优先级10）
    MotionControlMode joint_position_mode;
    joint_position_mode.input_source = MotionControlMode::InputSource::INPUT_GDK;
    joint_position_mode.target = MotionControlMode::Target::TARGET_ARMS;
    joint_position_mode.control_mode = MotionControlMode::ControlMode::CTRL_JOINT_POSITION;
    joint_position_mode.safe_mode = MotionControlMode::SafeMode::SAFE_NORMAL;
    // priority 使用默认值10，可以不设置
    
    auto result = robot.SetControlMode(joint_position_mode);
    if (result == GDKRes::kSuccess) {
        std::cout << "成功切换到关节位控模式" << std::endl;
    } else {
        std::cout << "切换控制模式失败" << std::endl;
    }
    
    // 示例2: 切换到笛卡尔阻抗模式（设置自定义优先级）
    MotionControlMode cartesian_impedance_mode;
    cartesian_impedance_mode.input_source = MotionControlMode::InputSource::INPUT_VLA;
    cartesian_impedance_mode.target = MotionControlMode::Target::TARGET_LEFT_ARM;
    cartesian_impedance_mode.control_mode = MotionControlMode::ControlMode::CTRL_CARTESIAN_IMPEDANCE;
    cartesian_impedance_mode.safe_mode = MotionControlMode::SafeMode::SAFE_REDUCED;
    cartesian_impedance_mode.priority = 150; // 设置高优先级
    
    result = robot.SetControlMode(cartesian_impedance_mode);
    if (result == GDKRes::kSuccess) {
        std::cout << "成功切换到笛卡尔阻抗模式" << std::endl;
    } else {
        std::cout << "切换控制模式失败" << std::endl;
    }
    
    // 示例3: 切换到拖拽示教模式（使用默认优先级）
    MotionControlMode teach_mode;
    teach_mode.input_source = MotionControlMode::InputSource::INPUT_TELEOP;
    teach_mode.target = MotionControlMode::Target::TARGET_RIGHT_ARM;
    teach_mode.control_mode = MotionControlMode::ControlMode::CTRL_GRAVITY_COMP_TEACH;
    teach_mode.safe_mode = MotionControlMode::SafeMode::SAFE_REDUCED;
    // priority 使用默认值10
    
    result = robot.SetControlMode(teach_mode);
    if (result == GDKRes::kSuccess) {
        std::cout << "成功切换到拖拽示教模式" << std::endl;
    } else {
        std::cout << "切换控制模式失败" << std::endl;
    }
    
    // 示例4: 安全停止（最高优先级）
    MotionControlMode stop_mode;
    stop_mode.input_source = MotionControlMode::InputSource::INPUT_AUTO;
    stop_mode.target = MotionControlMode::Target::TARGET_ARMS;
    stop_mode.control_mode = MotionControlMode::ControlMode::CTRL_AUTO_POS;
    stop_mode.safe_mode = MotionControlMode::SafeMode::SAFE_STOP;
    stop_mode.priority = 255; // 最高优先级
    
    result = robot.SetControlMode(stop_mode);
    if (result == GDKRes::kSuccess) {
        std::cout << "成功执行安全停止" << std::endl;
    } else {
        std::cout << "安全停止失败" << std::endl;
    }
    
    return 0;
}