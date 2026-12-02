cmake_minimum_required(VERSION 3.10) # 确保版本足够新
project(c++_exmaple)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)
if(NOT DEFINED ENV{GDK_HOME})
    set(GDK_HOME_PATH /home/agi)   
else()
    set(GDK_HOME_PATH $ENV{GDK_HOME})          
endif()

function(add_adapter name)
    add_executable(${name} src/${name}.cpp)

    if(CMAKE_SYSTEM_PROCESSOR STREQUAL "x86_64")
        target_include_directories(${name} PRIVATE ${GDK_HOME_PATH}/app/gdk/build_dep/cpp/x86_64/include)
        target_link_libraries(${name} PRIVATE ${GDK_HOME_PATH}/app/gdk/build_dep/cpp/x86_64/lib/libgdk_adapter.so)        
    elseif(CMAKE_SYSTEM_PROCESSOR STREQUAL "aarch64")
        target_include_directories(${name} PRIVATE ${GDK_HOME_PATH}/app/gdk/build_dep/cpp/aarch64/include)
        target_link_libraries(${name} PRIVATE ${GDK_HOME_PATH}/app/gdk/build_dep/cpp/aarch64/lib/libgdk_adapter.so)     
    endif()    
endfunction()

add_adapter(mc_example)
add_adapter(pnc_example)
add_adapter(camera_example)
add_adapter(imu_example)
add_adapter(lidar_example)
add_adapter(robot_body_example)
add_adapter(slam_example)

