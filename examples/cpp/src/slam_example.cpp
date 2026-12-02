#include <chrono>
#include <iostream>
#include <thread>
#include "gdk/gdk.h"

int main()
{
    agibot::gdk::Slam slam;
    agibot::gdk::Map map;
    std::cout << "Slam init" << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(3)); // 等待slam初始化完成

    slam.StartMapping();
    std::cout << "Start mapping" << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(1)); // 等待1秒开始获取里程计和地图信息
    for(int i = 0; i < 10; i++)
    {
        agibot::gdk::OdomInfo odom;
        if (slam.GetOdomInfo(odom) != agibot::gdk::GDKRes::kSuccess) {
            std::cout << "Failed to get odom info" << std::endl;
        } else {
            std::cout << "pose: (" << odom.pose.pose.position.x << ", " << odom.pose.pose.position.y << ", " << odom.pose.pose.position.z << ")" << std::endl;
            std::cout << "orientation (quaternion): x=" << odom.pose.pose.orientation.x 
                    << ", y=" << odom.pose.pose.orientation.y 
                    << ", z=" << odom.pose.pose.orientation.z 
                    << ", w=" << odom.pose.pose.orientation.w << std::endl;
        }
        uint32_t state;
        if (slam.GetSlamState(state) != agibot::gdk::GDKRes::kSuccess) {
            std::cout << "Failed to get slam state" << std::endl;
        } else {
            std::cout << "slam state: " << state << std::endl;
        }

        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    agibot::gdk::MapName map_name;
    map.GetCurrMap(map_name);
    std::cout << "Get current map: " << map_name.id << std::endl;

    std::vector<agibot::gdk::MapName> map_names;
    map.GetAllMap(map_names);
    for (const auto& name : map_names) {
        std::cout << "Map: " << name.id << ", " << name.name << ", is current: " << name.is_curr_map << std::endl;
    }
    slam.StopMapping();
    return 0;

}
