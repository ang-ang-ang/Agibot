#!/bin/bash

CURRENT_SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)

pkg_name=$1

if [ -z "$pkg_name" ]; then
    echo "Usage: $0 <pkg_name>"
    exit 1
fi

source /opt/ros/humble/setup.bash
export ROS_VERSION=2
export ROS_PYTHON_VERSION=3
export ROS_DOMAIN_ID=0
export ROS_LOCALHOST_ONLY=1
export ROS_DISTRO=humble
export RMW_IMPLEMENTATION=rmw_fastrtps_cpp
ros2 daemon stop
ros2 daemon start

source $CURRENT_SCRIPT_DIR/../../share/genie_msgs/local_setup.bash
source $CURRENT_SCRIPT_DIR/../share/$pkg_name/local_setup.bash
# 调用env.sh并传递绝对路径参数，确保路径正确
ENV_SH_PATH="$(cd "$CURRENT_SCRIPT_DIR/../.." && pwd)/env.sh"
if [ -f "$ENV_SH_PATH" ]; then
    source "$ENV_SH_PATH" "$(cd "$CURRENT_SCRIPT_DIR/../.." && pwd)"
else
    echo "env.sh not found at $ENV_SH_PATH"
    exit 1
fi