#include <chrono>
#include <csignal>
#include <iostream>
#include <thread>

#include "gdk/gdk.h"

void signal_handler(int signum) {
    std::cout << "Interrupt signal (" << signum << ") received." << std::endl;
    exit(signum);
}

int main(int argc, char** argv) {
    if (argc != 8) {
        std::cerr << "Usage: " << argv[0]
                  << " position_x position_y position_z orientation_x "
                      "orientation_y orientation_z orientation_w"
                  << std::endl;
        return 1;
    }
    double position_x = std::stod(argv[1]);
    double position_y = std::stod(argv[2]);
    double position_z = std::stod(argv[3]);
    double orientation_x = std::stod(argv[4]);
    double orientation_y = std::stod(argv[5]);
    double orientation_z = std::stod(argv[6]);
    double orientation_w = std::stod(argv[7]);
    agibot::gdk::Pnc pnc;
    std::cout << "Pnc init" << std::endl;
    agibot::gdk::NaviReq navi_req;
    navi_req.target.position.x = position_x;
    navi_req.target.position.y = position_y;
    navi_req.target.position.z = position_z;
    navi_req.target.orientation.x = orientation_x;
    navi_req.target.orientation.y = orientation_y;
    navi_req.target.orientation.z = orientation_z;
    navi_req.target.orientation.w = orientation_w;

    std::this_thread::sleep_for(std::chrono::seconds(1));

    auto res = pnc.NormalNavi(navi_req);
    if (res != agibot::gdk::GDKRes::kSuccess) {
        std::cerr << "NormalNavi failed" << std::endl;
        return 1;
    }
    std::this_thread::sleep_for(std::chrono::seconds(1));
    
    // Get task_id from task state
    agibot::gdk::PNCTaskState task_state;
    res = pnc.GetTaskState(task_state);
    if (res != agibot::gdk::GDKRes::kSuccess) {
        std::cerr << "GetTaskState failed" << std::endl;
        return 1;
    }
    uint32_t task_id = task_state.id;
    std::cout << "Task ID: " << task_id << std::endl;
    
    std::cout << "PauseTask" << std::endl;
    res = pnc.PauseTask(task_id);

    if (res != agibot::gdk::GDKRes::kSuccess) {
        std::cerr << "PauseTask failed" << std::endl;
        return 1;
    }
    std::cout << "ResumeTask" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    res = pnc.ResumeTask(task_id);
    if (res != agibot::gdk::GDKRes::kSuccess) {
        std::cerr << "ResumeTask failed" << std::endl;
        return 1;
    }
    std::cout << "CancelTask" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    res = pnc.CancelTask(task_id);
    if (res != agibot::gdk::GDKRes::kSuccess) {
        std::cerr << "CancelTask failed" << std::endl;
        return 1;
    }
    std::this_thread::sleep_for(std::chrono::seconds(1));

    // until ctrl c to exit
    std::signal(SIGINT, signal_handler);
    while (true) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    return 0;
}