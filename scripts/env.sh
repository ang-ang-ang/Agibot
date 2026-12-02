#!/bin/bash
# 获取脚本所在目录作为默认目录
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

if [ -z "$1" ]; then
  DIR="$SCRIPT_DIR"
else
  DIR="$1"
fi

SO_DIRS=$(find "$DIR/lib" -type f -name '*.so' -printf '%h\n' | sort -u)

NEW_LIB_PATH=$(tr '\n' ':' <<< "$SO_DIRS")
NEW_LIB_PATH=${NEW_LIB_PATH%:}

if [[ -n "$NEW_LIB_PATH" ]]; then
  export LD_LIBRARY_PATH="${LD_LIBRARY_PATH}:$NEW_LIB_PATH"
fi

echo "updated LD_LIBRARY_PATH: $LD_LIBRARY_PATH"

BIN_PATH=$(readlink -f "$DIR/bin")
export PATH="$PATH:$(realpath "$BIN_PATH")"

export PYTHONPATH="$DIR/gdk/lib:$PYTHONPATH"

echo "updated PYTHONPATH: $PYTHONPATH"

export APP_CONF_PATH="$DIR/gdk/config/app_conf.yml"

# 获取本地 IP 地址 - 优先使用 ip 命令，如果不存在则尝试使用 ifconfig
if command -v ip &> /dev/null; then
    local_ip=$(ip -o -4 addr list | grep '10.42.1.' | awk '{print $4}' | cut -d/ -f1)
elif command -v ifconfig &> /dev/null; then
    local_ip=$(ifconfig | grep 'inet ' | awk '{print $2}' | grep '^10\.42\.1\.' | head -n 1)
else
    echo "警告: 未找到 ip 或 ifconfig 命令，无法获取网络地址"
    local_ip=""
fi

# 检查是否获取到 IP 地址
if [ -z "$local_ip" ]; then
    echo "WARN no ip in 10.42.1.* found, can not communicate with robot"
    return 0
else
    export LOCATOR_IP=${local_ip}
    export AORTA_DISCOVERY_URI=http://10.42.1.101:2379
    export AORTA_DISPATCHER_THREAD_NUM=6
fi

# 转发成功提示（路由存在则提示）
if command -v ip >/dev/null 2>&1; then
  if ip route show 10.42.0.0/24 2>/dev/null | grep -q "via 10.42.1.101"; then
    echo "Route forwarding ready: added route 10.42.0.0/24 via 10.42.1.101"
  else
    sudo apt-get update >/dev/null 2>&1 || true
    sudo apt-get install -y iproute2 >/dev/null 2>&1 || true
    sudo ip route add 10.42.0.0/24 via 10.42.1.101 >/dev/null 2>&1 || true
  fi
fi

