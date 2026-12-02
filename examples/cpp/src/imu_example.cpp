#include <iostream>
#include <iomanip>
#include <chrono>
#include <thread>
#include "gdk/gdk.h"

int main()
{
    std::cout << "IMU示例程序" << std::endl;
    agibot::gdk::Imu imu;
    std::this_thread::sleep_for(std::chrono::seconds(1)); // 等待1秒以确保DDS连接建立

    agibot::gdk::ImuType imu_type = agibot::gdk::ImuType::kImuChassis;
    std::shared_ptr<agibot::gdk::ImuData> imu_data;
    imu.GetLatestImu(imu_type, 500.0, imu_data);

    if (imu_data != nullptr) {
        std::cout << "\n--- IMU数据 ---" << std::endl;
        std::cout << "时间戳: " << imu_data->timestamp_ns << std::endl;

        // 角速度
        std::cout << "角速度: x=" << imu_data->angular_velocity.x << ", "
                  << "y=" << imu_data->angular_velocity.y << ", "
                  << "z=" << imu_data->angular_velocity.z << std::endl;

        // 线性加速度
        std::cout << "线性加速度: x=" << imu_data->linear_acceleration.x << ", "
                  << "y=" << imu_data->linear_acceleration.y << ", "
                  << "z=" << imu_data->linear_acceleration.z << std::endl;

        // 查找最近的IMU数据
        for (int i = 0; i < 10; ++i) {
            std::shared_ptr<agibot::gdk::ImuData> imu_data_nearest;
            agibot::gdk::GDKRes res = imu.GetNearestImu(
                imu_type,
                imu_data->timestamp_ns - 1000000000LL, // 往前1秒
                1000.0,
                imu_data_nearest
            );
            if (res == agibot::gdk::GDKRes::kSuccess && imu_data_nearest != nullptr) {
                std::cout << "✅ 最近IMU数据: " << imu_data_nearest->timestamp_ns << std::endl;
                std::cout << std::fixed << std::setprecision(4);
                std::cout << "角速度: x=" << imu_data_nearest->angular_velocity.x
                          << ", y=" << imu_data_nearest->angular_velocity.y
                          << ", z=" << imu_data_nearest->angular_velocity.z << std::endl;
                std::cout << "线性加速度: x=" << imu_data_nearest->linear_acceleration.x
                          << ", y=" << imu_data_nearest->linear_acceleration.y
                          << ", z=" << imu_data_nearest->linear_acceleration.z << std::endl;
            } else {
                std::cout << "❌ 未找到最近的 IMU 数据" << std::endl;
            }
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
    } else {
        std::cout << "未收到IMU数据" << std::endl;
    }
    return 0;
}