#include <iostream>
#include <chrono>
#include <thread>
#include <memory>
#include "gdk/gdk.h"

int main() {
    agibot::gdk::Lidar lidar;

    // 可选类型: kLidarFront（前部雷达）、kLidarBack（后部雷达）
    agibot::gdk::LidarType lidar_type = agibot::gdk::LidarType::kLidarFront;
    std::this_thread::sleep_for(std::chrono::seconds(1)); // 等待1秒以确保DDS连接建立
    std::shared_ptr<agibot::gdk::PointCloud> pointcloud = std::make_shared<agibot::gdk::PointCloud>();
    lidar.GetLatestPointCloud(lidar_type, 500.0, pointcloud);

    if (pointcloud != nullptr) {
        std::cout << "✅ 时间戳: " << pointcloud->timestamp_ns << std::endl;
        std::cout << "点云尺寸: " << pointcloud->width << " x " << pointcloud->height << std::endl;
        std::cout << "点步长: " << pointcloud->point_step << std::endl;
        std::cout << "行步长: " << pointcloud->row_step << std::endl;
        std::cout << "是否大端序: " << (pointcloud->is_bigendian ? "是" : "否") << std::endl;
        std::cout << "是否密集: " << (pointcloud->is_dense ? "是" : "否") << std::endl;

        // 打印字段信息
        std::cout << "字段数量: " << pointcloud->fields.size() << std::endl;
        for (size_t j = 0; j < pointcloud->fields.size(); ++j) {
            const auto& field = pointcloud->fields[j];
            std::cout << "  字段 " << (j + 1) << ": " << field.name
                      << " (偏移: " << field.offset
                      << ", 类型: " << field.datatype
                      << ", 数量: " << field.count << ")" << std::endl;
        }

        // 查找最近的点云数据
        std::shared_ptr<agibot::gdk::PointCloud> pointcloud_nearest = std::make_shared<agibot::gdk::PointCloud>();
        agibot::gdk::GDKRes res = lidar.GetNearestPointCloud(
            lidar_type,
            pointcloud->timestamp_ns - 1000000000LL, // 往前1秒
            1000.0,
            pointcloud_nearest
        );
        if (res == agibot::gdk::GDKRes::kSuccess && pointcloud_nearest != nullptr) {
            std::cout << "✅ 最近点云数据: " << pointcloud_nearest->timestamp_ns << std::endl;
            std::cout << "点云尺寸: " << pointcloud_nearest->width << " x " << pointcloud_nearest->height << std::endl;
        } else {
            std::cout << "❌ 未找到最近的 Front 雷达数据" << std::endl;
        }
    } else {
        std::cout << "未获取到点云数据" << std::endl;
    }
    return 0;
}