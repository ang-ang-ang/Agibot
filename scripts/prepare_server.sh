#!/bin/bash

# 创建并进入日志目录
log_dir=/data/logs/
mkdir -p "$log_dir"
cd "$log_dir" || exit 1

# 用 ln -sfn 创建软链；失败就重试一次
# 用法: make_link_retry <target> <link>
make_link_retry() {
  local target="$1" link="$2"

  if ln -sfn -- "$target" "$link"; then
    echo "OK: $link -> $target"
    return 0
  fi

  sleep 0.2
  if ln -sfn -- "$target" "$link"; then
    echo "OK(after retry): $link -> $target"
    return 0
  fi

  echo "WARN: 创建软链失败: $link -> $target" >&2
  return 1
}

make_link_retry /home/agi/app/gdk/scripts/install_example.sh install_example.sh
make_link_retry /home/agi/app/gdk/installer/examples.tar.gz examples.tar.gz
make_link_retry /home/agi/app/gdk/scripts/install.sh install.sh
make_link_retry /home/agi/app/gdk/installer/server_installer.tar.gz server_installer.tar.gz
make_link_retry /home/agi/app/gdk/site site
# corobot.whl, corobot_client.whl
make_link_retry /home/agi/app/share/corobot/corobot_pkg.tar.gz corobot_pkg.tar.gz
make_link_retry /home/agi/app/share/corobot/install_corobot.sh install_corobot.sh
# corobot-client-cpp
make_link_retry /home/agi/app/share/corobot/corobot_client_cpp_pkg.tar.gz corobot_client_cpp_pkg.tar.gz
make_link_retry /home/agi/app/share/corobot/install_corobot_client_cpp.sh install_corobot_client_cpp.sh

# 创建自签名证书的函数
create_self_signed_cert() {
  local cert_dir="$log_dir"
  local cert_file="$cert_dir/server.crt"
  local key_file="$cert_dir/server.key"
  
  # 如果证书已存在，跳过创建
  if [ -f "$cert_file" ] && [ -f "$key_file" ]; then
    echo "证书文件已存在，跳过创建"
    return 0
  fi
  
  # 使用openssl创建自签名证书
  openssl req -x509 -newkey rsa:4096 -nodes \
    -keyout "$key_file" \
    -out "$cert_file" \
    -days 365 \
    -subj "/C=CN/ST=State/L=City/O=Organization/CN=localhost" \
    -addext "subjectAltName=DNS:localhost,DNS:*.local,IP:127.0.0.1" 2>/dev/null
  
  if [ $? -eq 0 ] && [ -f "$cert_file" ] && [ -f "$key_file" ]; then
    #echo "自签名证书创建成功: $cert_file"
    chmod 600 "$key_file"
    chmod 644 "$cert_file"
    return 0
  else
    echo "WARN: 创建自签名证书失败" >&2
    return 1
  fi
}



# 启动HTTP服务器，使用8849端口
# 先检查是否已存在8849端口的进程,如果存在则先停止再启动
if lsof -i :8849 > /dev/null 2>&1; then
    kill -9 $(lsof -t -i :8849)
    echo "8849端口已被占用, 已停止占用该端口的进程"
fi

# 启动HTTPS服务器，使用8850端口
# 先检查是否已存在8850端口的进程,如果存在则先停止再启动
if lsof -i :8850 > /dev/null 2>&1; then
    kill -9 $(lsof -t -i :8850)
    echo "8850端口已被占用, 已停止占用该端口的进程"
fi

# 创建自签名证书
create_self_signed_cert
