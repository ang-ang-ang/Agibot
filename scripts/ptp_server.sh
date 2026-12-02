#!/bin/bash

# 清理函数
cleanup() {
    echo ""
    echo "正在清理进程..."

    if [ -n "$PHC2SYS_PID" ]; then
        echo "停止 phc2sys (PID: $PHC2SYS_PID)"
        sudo kill $PHC2SYS_PID 2>/dev/null || true
    fi

    if [ -n "$PTP4L_PID" ]; then
        echo "停止 ptp4l (PID: $PTP4L_PID)"
        sudo kill $PTP4L_PID 2>/dev/null || true
    fi

    echo "清理 phc2sys 进程..."
    sudo pkill -f "phc2sys.*ptp1" 2>/dev/null || true
    echo "清理 ptp4l 进程..."
    sudo pkill -f "ptp4l.*enp1s0" 2>/dev/null || true
    echo "清理 tail 进程..."
    pkill -f "tail.*phc2sys_output" 2>/dev/null || true

    # 清理临时文件
    rm -f "$PHC2SYS_OUTPUT" "$NS_SYNC_COUNT_FILE" "/tmp/phc2sys_pid_$$" "/tmp/phc2sys_done_$$"

    echo "清理完成"
    exit 0
}


trap cleanup SIGINT SIGTERM EXIT

# 纳秒级别同步阈值：1000 纳秒
NS_THRESHOLD=1000
# 需要连续达到纳秒级别的次数才停止
NS_SYNC_REQUIRED=10


NS_SYNC_COUNT_FILE="/tmp/phc2sys_ns_sync_count_$$"
PHC2SYS_OUTPUT="/tmp/phc2sys_output_$$"
rm -f "$PHC2SYS_OUTPUT" "$NS_SYNC_COUNT_FILE"

echo "启动 phc2sys，等待同步到纳秒级别..."


sudo phc2sys -s /dev/ptp1 -c CLOCK_REALTIME -m F 1.0 -O 0 > "$PHC2SYS_OUTPUT" 2>&1 &
PHC2SYS_PID=$!
echo "phc2sys 已启动 (PID: $PHC2SYS_PID)"


echo "$PHC2SYS_PID" > "/tmp/phc2sys_pid_$$"


tail -f "$PHC2SYS_OUTPUT" 2>/dev/null | while IFS= read -r line; do
    echo "$line"  

    if echo "$line" | grep -qE "(offset|phc offset)"; then

        offset_ns=$(echo "$line" | grep -oE "offset[[:space:]]+[-]?[0-9]+" | awk '{print $2}')
        
        if [ -n "$offset_ns" ]; then

            offset_abs=$(echo "$offset_ns" | sed 's/^-//')
            
            if [ "$offset_abs" -lt "$NS_THRESHOLD" ] 2>/dev/null; then

                if [ -f "$NS_SYNC_COUNT_FILE" ]; then
                    ns_sync_count=$(cat "$NS_SYNC_COUNT_FILE")
                    ns_sync_count=$((ns_sync_count + 1))
                else
                    ns_sync_count=1
                fi
                echo "$ns_sync_count" > "$NS_SYNC_COUNT_FILE"
                
                echo "✓ phc2sys 同步已达到纳秒级别: ${offset_ns} 纳秒 (连续 ${ns_sync_count}/${NS_SYNC_REQUIRED} 次)"
                
                if [ "$ns_sync_count" -ge "$NS_SYNC_REQUIRED" ]; then
                    echo ""
                    echo "✓✓✓ phc2sys 已同步到纳秒级别，停止 phc2sys..."
                    
                    if [ -f "/tmp/phc2sys_pid_$$" ]; then
                        phc2sys_pid=$(cat "/tmp/phc2sys_pid_$$")
                        if kill -0 "$phc2sys_pid" 2>/dev/null; then
                            sudo kill "$phc2sys_pid" 2>/dev/null || true
                            echo "✓ phc2sys 已停止"
                        fi
                    fi
                    pkill -f "tail.*phc2sys_output" 2>/dev/null || true
                    
                    touch "/tmp/phc2sys_done_$$"
                    
                    rm -f "$PHC2SYS_OUTPUT" "$NS_SYNC_COUNT_FILE"
                    
                    break
                fi
            else

                if [ -f "$NS_SYNC_COUNT_FILE" ]; then
                    rm -f "$NS_SYNC_COUNT_FILE"
                fi
            fi
        fi
    fi
    
    if [ -f "/tmp/phc2sys_pid_$$" ]; then
        phc2sys_pid=$(cat "/tmp/phc2sys_pid_$$")
        if ! kill -0 "$phc2sys_pid" 2>/dev/null; then
            echo "phc2sys 进程已退出"
            break
        fi
    fi
done

if [ -f "/tmp/phc2sys_done_$$" ]; then
    echo ""
    echo "启动 ptp4l..."
    
    rm -f "/tmp/phc2sys_pid_$$" "/tmp/phc2sys_done_$$"
    
    sudo ptp4l -2 -E -i enp1s0 -S -m
else

    echo "phc2sys 未完成同步，退出"
    cleanup
fi
