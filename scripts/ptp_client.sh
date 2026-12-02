#!/bin/bash

# 检查root权限
if [ "$EUID" -ne 0 ]; then
    echo "错误: 需要root权限来设置系统时间"
    echo "请使用: sudo $0"
    exit 1
fi

echo "停止系统时间同步服务..."
systemctl stop systemd-timesyncd 2>/dev/null || true
systemctl stop chronyd 2>/dev/null || true
systemctl stop ntpd 2>/dev/null || true
systemctl stop ntp 2>/dev/null || true
timedatectl set-ntp false 2>/dev/null || true

# 查找IP为10.42.1.*的网口
INTERFACE=""
for iface in $(ip -o link show | awk -F': ' '{print $2}'); do
    if [ "$iface" = "lo" ]; then
        continue
    fi
    ip_addr=$(ip -4 addr show dev $iface 2>/dev/null | grep -oP 'inet \K[0-9.]+' | head -1)
    if [ -n "$ip_addr" ] && [[ $ip_addr =~ ^10\.42\.1\. ]]; then
        INTERFACE="$iface"
        break
    fi
done

if [ -z "$INTERFACE" ]; then
    echo "未找到IP为10.42.1.*的网口"
    exit 1
fi

echo "找到网口: $INTERFACE"

# 查找PTP设备
PTP_DEVICE=""
for ptp_dev in /dev/ptp*; do
    if [ -c "$ptp_dev" ]; then
        PTP_DEVICE="$ptp_dev"
        break
    fi
done

if [ -z "$PTP_DEVICE" ]; then
    echo "警告: 未找到PTP设备，将仅同步系统时钟"
    HAS_PTP_DEVICE=false
else
    echo "找到PTP设备: $PTP_DEVICE"
    HAS_PTP_DEVICE=true
fi

# 配置参数
SYNC_TIME=60
MAX_OFFSET_NS=${MAX_OFFSET_NS:-1000000}  # 1毫秒 = 1000000纳秒
TARGET_SYNC_COUNT=${TARGET_SYNC_COUNT:-1}
DEBUG_MODE=${DEBUG_MODE:-false}  # 调试模式：显示原始输出

# 进程ID
ptp4l_pid=""
phc2sys_pid=""
monitor_ptp4l_pid=""
monitor_phc2sys_pid=""

# 清理函数
cleanup() {
    echo ""
    echo "正在清理进程..."
    [ -n "$monitor_ptp4l_pid" ] && kill $monitor_ptp4l_pid 2>/dev/null || true
    [ -n "$monitor_phc2sys_pid" ] && kill $monitor_phc2sys_pid 2>/dev/null || true
    [ -n "$ptp4l_pid" ] && kill $ptp4l_pid 2>/dev/null || true
    [ -n "$phc2sys_pid" ] && kill $phc2sys_pid 2>/dev/null || true
    pkill -f "ptp4l.*$INTERFACE" 2>/dev/null || true
    [ "$HAS_PTP_DEVICE" = true ] && pkill -f "phc2sys.*$PTP_DEVICE" 2>/dev/null || true
    pkill -f "tail.*ptp4l_output" 2>/dev/null || true
    pkill -f "tail.*phc2sys_output" 2>/dev/null || true
    rm -f "/tmp/ptp4l_output_$$" "/tmp/phc2sys_output_$$" \
         "/tmp/ptp4l_sync_count_$$" "/tmp/phc2sys_sync_count_$$" \
         "/tmp/ptp4l_done_$$" "/tmp/phc2sys_done_$$"
    echo "清理完成"
    exit 0
}

trap cleanup INT TERM EXIT

# 统一的offset解析函数
# ptp4l 输出: "master offset -1234 s0" 或 "offset -1234"
# phc2sys 输出: "phc offset -1234" 或 "offset -1234"
# 返回值: offset值（纳秒，可能是负数）
parse_offset() {
    local line="$1"
    local offset=""

    # 优先匹配 "master offset" 或 "phc offset"
    if echo "$line" | grep -qE "(master offset|phc offset)"; then
        offset=$(echo "$line" | grep -oE "(master offset|phc offset)[[:space:]]+[-]?[0-9]+" | awk '{print $NF}')
    # 匹配单独的 "offset"
    elif echo "$line" | grep -qE "offset[[:space:]]+[-]?[0-9]+"; then
        offset=$(echo "$line" | grep -oE "offset[[:space:]]+[-]?[0-9]+" | awk '{print $2}')
    fi

    echo "$offset"
}

# 监控函数：检查offset是否在目标范围（0-1ms，正值）
monitor_sync() {
    local output_file=$1
    local sync_count_file=$2
    local done_file=$3
    local process_name=$4
    local target_pid=$5

    # 等待文件存在
    local wait_count=0
    while [ ! -f "$output_file" ] && [ $wait_count -lt 50 ]; do
        sleep 0.1
        wait_count=$((wait_count + 1))
    done

    if [ ! -f "$output_file" ]; then
        echo "错误: 监控文件 $output_file 不存在"
        return 1
    fi

    tail -f "$output_file" 2>/dev/null | while IFS= read -r line || break; do
        # 调试模式：显示所有输出
        if [ "$DEBUG_MODE" = "true" ]; then
            echo "[$process_name] $line" >&2
        fi

        # 检查是否包含offset信息
        if echo "$line" | grep -qE "(master offset|phc offset|offset)"; then
            offset_ns=$(parse_offset "$line")

            if [ -n "$offset_ns" ]; then
                # 计算绝对值（用于显示）
                offset_abs=$(echo "$offset_ns" | sed 's/^-//')
                # 转换为毫秒显示（offset单位是纳秒）
                offset_ms=$(echo "$offset_ns" | awk '{printf "%.3f", ($1 < 0 ? -$1 : $1)/1000000}')

                printf "\r[%s] 偏移: %s ns (%.3f ms)" "$process_name" "$offset_ns" "$offset_ms"

                # 检查是否在目标范围：0-1ms，正值（单位：纳秒）
                # 条件：不是负数 && >= 0 && <= 1000000纳秒（1毫秒）
                if ! echo "$offset_ns" | grep -q "^-" && [ "$offset_ns" -ge 0 ] 2>/dev/null && [ "$offset_ns" -le "$MAX_OFFSET_NS" ] 2>/dev/null; then
                    if [ -f "$sync_count_file" ]; then
                        count=$(cat "$sync_count_file")
                        count=$((count + 1))
                    else
                        count=1
                    fi
                    echo "$count" > "$sync_count_file"
                    printf " ✓ [%d/%d]" "$count" "$TARGET_SYNC_COUNT"

                    if [ "$count" -ge "$TARGET_SYNC_COUNT" ]; then
                        echo ""
                        echo "$process_name 已同步到目标范围 (0-1ms，正值)，立即停止..."
                        # 立即停止进程，避免继续调整导致偏移变化
                        kill "$target_pid" 2>/dev/null || true
                        sleep 0.1
                        # 确保进程已停止
                        kill -9 "$target_pid" 2>/dev/null || true
                        touch "$done_file"
                        break
                    fi
                else
                    rm -f "$sync_count_file"
                    if echo "$offset_ns" | grep -q "^-"; then
                        printf " (负值)"
                    else
                        printf " (超出范围)"
                    fi
                fi
                printf "        "
            fi
        fi
    done
}

# 启动ptp4l
echo "启动ptp4l进行时钟同步..."
PTP4L_OUTPUT="/tmp/ptp4l_output_$$"
rm -f "$PTP4L_OUTPUT" "/tmp/ptp4l_sync_count_$$" "/tmp/ptp4l_done_$$"

ptp4l -2 -E -i "$INTERFACE" -S -s -m > "$PTP4L_OUTPUT" 2>&1 &
ptp4l_pid=$!
echo "ptp4l已启动 (PID: $ptp4l_pid)"
echo "输出文件: $PTP4L_OUTPUT"

# 等待文件创建并检查进程
sleep 1
if [ ! -f "$PTP4L_OUTPUT" ]; then
    echo "错误: 无法创建输出文件 $PTP4L_OUTPUT"
    exit 1
fi

if ! kill -0 "$ptp4l_pid" 2>/dev/null; then
    echo "错误: ptp4l 进程已退出"
    echo "最后几行输出:"
    tail -10 "$PTP4L_OUTPUT" 2>/dev/null || echo "无输出"
    exit 1
fi

# 启动监控
monitor_sync "$PTP4L_OUTPUT" "/tmp/ptp4l_sync_count_$$" "/tmp/ptp4l_done_$$" "ptp4l" "$ptp4l_pid" &
monitor_ptp4l_pid=$!
echo "监控已启动 (PID: $monitor_ptp4l_pid)"

# 等待同步完成，必须达到目标范围（0-1ms，正值）才停止
echo "等待 ptp4l 同步到目标范围 (0-1ms，正值)..."
echo "提示: 如果长时间无输出，可以设置 DEBUG_MODE=true 查看详细信息"
for i in $(seq 1 $SYNC_TIME); do
    if [ -f "/tmp/ptp4l_done_$$" ]; then
        break
    fi
    # 每10秒显示一次状态
    if [ $((i % 10)) -eq 0 ]; then
        if [ -f "$PTP4L_OUTPUT" ]; then
            line_count=$(wc -l < "$PTP4L_OUTPUT" 2>/dev/null || echo "0")
            echo "已运行 ${i} 秒，输出 ${line_count} 行..."
        fi
    fi
    sleep 1
done

# 如果还没达到目标，继续等待直到达到
if [ ! -f "/tmp/ptp4l_done_$$" ]; then
    echo "继续等待 ptp4l 同步到目标范围..."
    while [ ! -f "/tmp/ptp4l_done_$$" ]; do
        # 检查当前offset（使用统一的解析函数）
        last_line=$(tail -5 "$PTP4L_OUTPUT" 2>/dev/null | grep -E "(master offset|offset)" | tail -1)
        if [ -n "$last_line" ]; then
            current_offset=$(parse_offset "$last_line")
            if [ -n "$current_offset" ]; then
                # 检查是否在目标范围：0-1ms，正值（单位：纳秒）
                if ! echo "$current_offset" | grep -q "^-" && [ "$current_offset" -ge 0 ] 2>/dev/null && [ "$current_offset" -le "$MAX_OFFSET_NS" ] 2>/dev/null; then
                    # 在目标范围内，检查是否连续达到
                    if [ -f "/tmp/ptp4l_sync_count_$$" ]; then
                        count=$(cat "/tmp/ptp4l_sync_count_$$")
                        count=$((count + 1))
                    else
                        count=1
                    fi
                    echo "$count" > "/tmp/ptp4l_sync_count_$$"

                    if [ "$count" -ge "$TARGET_SYNC_COUNT" ]; then
                        echo "ptp4l 已同步到目标范围 (0-1ms，正值)，立即停止..."
                        # 立即停止 ptp4l，避免继续调整导致偏移变成负值
                        [ -n "$ptp4l_pid" ] && kill $ptp4l_pid 2>/dev/null || true
                        sleep 0.1
                        [ -n "$ptp4l_pid" ] && kill -9 $ptp4l_pid 2>/dev/null || true
                        touch "/tmp/ptp4l_done_$$"
                        break
                    fi
                else
                    # 不在目标范围，重置计数
                    rm -f "/tmp/ptp4l_sync_count_$$"
                fi
            fi
        fi
        sleep 1
    done
fi

kill $monitor_ptp4l_pid 2>/dev/null || true
wait $monitor_ptp4l_pid 2>/dev/null || true
[ -n "$ptp4l_pid" ] && kill $ptp4l_pid 2>/dev/null || true
wait $ptp4l_pid 2>/dev/null || true
echo ""

# 显示最终结果
last_line=$(tail -20 "$PTP4L_OUTPUT" 2>/dev/null | grep -E "(master offset|offset)" | tail -1)
if [ -n "$last_line" ]; then
    final_offset=$(parse_offset "$last_line")
    if [ -n "$final_offset" ]; then
        final_offset_ms=$(echo "$final_offset" | awk '{printf "%.3f", ($1 < 0 ? -$1 : $1)/1000000}')
        echo "ptp4l 最终偏移: $final_offset ns ($final_offset_ms ms)"
        if ! echo "$final_offset" | grep -q "^-" && [ "$final_offset" -ge 0 ] 2>/dev/null && [ "$final_offset" -le "$MAX_OFFSET_NS" ] 2>/dev/null; then
            echo "✓ ptp4l 同步成功，偏移在目标范围 (0-1ms，正值)"
        fi
    fi
fi

# 如果有PTP设备，启动phc2sys
if [ "$HAS_PTP_DEVICE" = true ]; then
    echo "启动phc2sys将系统时钟同步到PTP设备..."
    PHC2SYS_OUTPUT="/tmp/phc2sys_output_$$"
    rm -f "$PHC2SYS_OUTPUT" "/tmp/phc2sys_sync_count_$$" "/tmp/phc2sys_done_$$"

    phc2sys -s CLOCK_REALTIME -c "$PTP_DEVICE" -m F 1.0 -O 0 > "$PHC2SYS_OUTPUT" 2>&1 &
    phc2sys_pid=$!
    echo "phc2sys已启动 (PID: $phc2sys_pid)"

    sleep 0.5

    # 启动监控
    monitor_sync "$PHC2SYS_OUTPUT" "/tmp/phc2sys_sync_count_$$" "/tmp/phc2sys_done_$$" "phc2sys" "$phc2sys_pid" &
    monitor_phc2sys_pid=$!

    # 等待同步完成，必须达到目标范围（0-1ms，正值）才停止
    echo "等待 phc2sys 同步到目标范围 (0-1ms，正值)..."
    for i in $(seq 1 $SYNC_TIME); do
        if [ -f "/tmp/phc2sys_done_$$" ]; then
            break
        fi
        sleep 1
    done

    # 如果还没达到目标，继续等待直到达到
    if [ ! -f "/tmp/phc2sys_done_$$" ]; then
        echo "继续等待 phc2sys 同步到目标范围..."
        while [ ! -f "/tmp/phc2sys_done_$$" ]; do
            # 检查当前offset（使用统一的解析函数）
            last_line=$(tail -5 "$PHC2SYS_OUTPUT" 2>/dev/null | grep -E "(phc offset|offset)" | tail -1)
            if [ -n "$last_line" ]; then
                current_offset=$(parse_offset "$last_line")
                if [ -n "$current_offset" ]; then
                    # 检查是否在目标范围：0-1ms，正值（单位：纳秒）
                    if ! echo "$current_offset" | grep -q "^-" && [ "$current_offset" -ge 0 ] 2>/dev/null && [ "$current_offset" -le "$MAX_OFFSET_NS" ] 2>/dev/null; then
                        # 在目标范围内，检查是否连续达到
                        if [ -f "/tmp/phc2sys_sync_count_$$" ]; then
                            count=$(cat "/tmp/phc2sys_sync_count_$$")
                            count=$((count + 1))
                        else
                            count=1
                        fi
                        echo "$count" > "/tmp/phc2sys_sync_count_$$"

                        if [ "$count" -ge "$TARGET_SYNC_COUNT" ]; then
                            echo "phc2sys 已同步到目标范围 (0-1ms，正值)，立即停止..."
                            # 立即停止 phc2sys，避免继续调整导致偏移变成负值
                            [ -n "$phc2sys_pid" ] && kill $phc2sys_pid 2>/dev/null || true
                            sleep 0.1
                            [ -n "$phc2sys_pid" ] && kill -9 $phc2sys_pid 2>/dev/null || true
                            touch "/tmp/phc2sys_done_$$"
                            break
                        fi
                    else
                        # 不在目标范围，重置计数
                        rm -f "/tmp/phc2sys_sync_count_$$"
                    fi
                fi
            fi
            sleep 1
        done
    fi

    kill $monitor_phc2sys_pid 2>/dev/null || true
    wait $monitor_phc2sys_pid 2>/dev/null || true
    [ -n "$phc2sys_pid" ] && kill $phc2sys_pid 2>/dev/null || true
    wait $phc2sys_pid 2>/dev/null || true
    echo ""

    # 显示最终结果
    last_line=$(tail -20 "$PHC2SYS_OUTPUT" 2>/dev/null | grep -E "(phc offset|offset)" | tail -1)
    if [ -n "$last_line" ]; then
        final_offset=$(parse_offset "$last_line")
        if [ -n "$final_offset" ]; then
            final_offset_ms=$(echo "$final_offset" | awk '{printf "%.3f", ($1 < 0 ? -$1 : $1)/1000000}')
            echo "phc2sys 最终偏移: $final_offset ns ($final_offset_ms ms)"
            if ! echo "$final_offset" | grep -q "^-" && [ "$final_offset" -ge 0 ] 2>/dev/null && [ "$final_offset" -le "$MAX_OFFSET_NS" ] 2>/dev/null; then
                echo "✓ phc2sys 同步成功，偏移在目标范围 (0-1ms，正值)"
            fi
        fi
    fi
fi

echo "同步完成"
cleanup
