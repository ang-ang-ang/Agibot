# Agibot GDK Python Bindings

Agibot GDK 的 Python 绑定库，提供机器人控制和传感器数据处理的 Python 接口。

## 功能特性

- **DDS 通信**: 支持发布/订阅模式的分布式数据服务，提供可靠的实时通信
- **多传感器支持**: 
  - 相机：支持多种相机类型（鱼眼、立体、深度相机）
  - IMU：提供姿态、角速度、线性加速度数据
  - 激光雷达：获取3D点云数据用于环境感知
- **运动控制**: 
  - 全身关节控制
  - 末端执行器控制
  - 机器人状态监控
- **SLAM 建图**: 同时定位与地图构建，支持实时建图和定位
- **导航控制**: 路径规划和导航控制，支持任务管理
- **地图管理**: 地图存储、切换、删除等管理功能

## 安装要求

### 系统要求
- Linux (x86_64 或 aarch64)
- Python 3.8+

### 依赖库
- pybind11 >= 2.6.0
- numpy >= 1.19.0
- protobuf >= 5.28.3

#### protobuf安装
```
sudo apt update && sudo apt install -y libprotobuf-dev protobuf-compiler
```
## 安装方法

### 从源码安装

```bash
pip install .
```


## 快速开始

### 基本使用

```python
import agibot_gdk
from agibot_gdk.dds import Node, GDKQoS

# 创建节点
node = Node("my_robot")

# 创建发布者
publisher = node.create_publisher(
    "sensor_data", 
    MyMessageType, 
    GDKQoS()
)

# 发布消息
message = MyMessageType()
message.data = "Hello World"
publisher.publish(message)
```

### DDS 通信示例

```python
import agibot_gdk
from agibot_gdk import dds
from proto.msgs_pb2 import Msg  # 假设的消息类型

# 创建节点
node = dds.Node("example_node")

# 配置 QoS
qos = dds.GDKQoS()
qos.history = dds.GDKQoSHistory.KEEP_LAST
qos.depth = 10
qos.reliability = dds.GDKQoSReliability.RELIABLE
qos.durability = dds.GDKQoSDurability.TRANSIENT_LOCAL

# 创建发布者
publisher = node.create_publisher("example_topic", Msg, qos)

# 创建发布信息
pub_info = agibot_gdk.PubMsgInfo()
pub_info.source_ts_ns = int(time.time() * 1e9)
pub_info.user_process_time = 1000  # 1ms
pub_info.frame_id = 1

# 发布消息
message = Msg()
message.name = "example_message"
publisher.publish(message, pub_info)

# 创建订阅者
def callback(message, msg_info):
    print(f"收到消息: {message}")
    print(f"消息信息: 发布ID={msg_info.publish_id}, 序列号={msg_info.seq}")
    print(f"时间戳: 发布={msg_info.publish_ts_ns}, 接收={msg_info.recv_ts_ns}")

subscriber = node.create_subscriber("example_topic", Msg, qos, callback)
```

### 服务调用示例

```python
import agibot_gdk
from agibot_gdk import dds
from proto.msgs_pb2 import Msg

# 创建节点
node = dds.Node("example_node")

# 配置 QoS
qos = dds.GDKQoS()

# 服务端：创建服务
def handler(req: Msg) -> Msg:
    resp = Msg()
    resp.name = req.name + "_resp"
    resp.num = time.time()
    return resp

service = node.create_service("/example_service", Msg, Msg, qos, handler)

# 客户端：创建客户端
client = node.create_client("/example_service", Msg, Msg, qos)

# 等待服务可用
client.wait_for_service(2000)

# 发送请求
request = Msg()
request.name = "hello_request"
response = client.call(request, 2000)
print(f"服务响应: {response}")
```

## API 参考

### DDS 通信模块

#### Node 类
主要的节点类，用于创建和管理通信组件。

```python
from agibot_gdk import dds
node = dds.Node(name: str)
```

**方法:**
- `create_publisher(topic_name, data_type, qos)` - 创建发布者
- `create_subscriber(topic_name, data_type, qos, callback)` - 创建订阅者
- `create_client(service_name, request_type, response_type, qos)` - 创建客户端
- `create_service(service_name, request_type, response_type, qos, callback)` - 创建服务
- `register_message(file_desc)` - 注册消息类型

#### QoS 配置

```python
from agibot_gdk import dds

qos = dds.GDKQoS()
qos.history = dds.GDKQoSHistory.KEEP_LAST      # 历史策略
qos.depth = 10                                 # 队列深度
qos.reliability = dds.GDKQoSReliability.RELIABLE  # 可靠性
qos.durability = dds.GDKQoSDurability.TRANSIENT_LOCAL  # 持久性
```

**QoS 选项:**
- **History**: `KEEP_LAST`, `KEEP_ALL`
- **Reliability**: `RELIABLE`, `BEST_EFFORT`
- **Durability**: `VOLATILE`, `TRANSIENT_LOCAL`

#### Publisher 类
发布者类，用于发布消息。

```python
publisher = node.create_publisher(topic_name, data_type, qos)
```

**方法:**
- `publish(message, pub_info)` - 发布消息

#### Subscriber 类
订阅者类，用于接收消息。

```python
subscriber = node.create_subscriber(topic_name, data_type, qos, callback)
```

**回调函数格式:**
```python
def callback(message, msg_info):
    # message: 接收到的消息对象
    # msg_info: 消息信息，包含时间戳、序列号等
    pass
```

#### Client 类
客户端类，用于调用服务。

```python
client = node.create_client(service_name, request_type, response_type, qos)
```

**方法:**
- `wait_for_service(timeout_ms)` - 等待服务可用
- `call(request, timeout_ms)` - 调用服务

#### Service 类
服务类，用于提供服务。

```python
service = node.create_service(service_name, request_type, response_type, qos, handler)
```

**处理函数格式:**
```python
def handler(request):
    # request: 请求消息对象
    # 返回: 响应消息对象
    return response
```

### 传感器接口

#### Camera 类
相机传感器接口，提供图像数据获取功能。

```python
camera = agibot_gdk.Camera()
```

**方法:**
- `get_latest_image(type, timeout)` - 获取最新图像
- `get_nearest_image(type, timestamp, timeout)` - 获取指定时间戳附近的图像
- `get_image_shape(type)` - 获取图像尺寸
- `get_image_fps(type)` - 获取图像帧率
- `get_image_latency(type, window_seconds)` - 获取图像延迟统计

**相机类型:**
- `kHeadBackFisheye` - 头部背部鱼眼相机
- `kHeadLeftFisheye` - 头部左侧鱼眼相机
- `kHeadRightFisheye` - 头部右侧鱼眼相机
- `kHeadStereoLeft` - 头部立体左相机
- `kHeadStereoRight` - 头部立体右相机
- `kHandLeftColor` - 左手相机
- `kHandRightColor` - 右手相机
- `kHeadColor` - 头部彩色相机
- `kHeadDepth` - 头部深度相机

#### Imu 类
IMU 传感器接口，提供惯性测量数据。

```python
imu = agibot_gdk.Imu()
```

**方法:**
- `get_latest_imu(type, timeout)` - 获取最新IMU数据
- `get_imu_nearest(type, timestamp, timeout)` - 获取指定时间戳附近的IMU数据

**IMU类型:**
- `kImuFront` - 前部IMU
- `kImuBack` - 后部IMU
- `kImuChassis` - 底盘IMU

#### Lidar 类
激光雷达传感器接口，提供点云数据。

```python
lidar = agibot_gdk.Lidar()
```

**方法:**
- `get_latest_pointcloud(type, timeout)` - 获取最新点云数据
- `get_nearest_pointcloud(type, timestamp, timeout)` - 获取指定时间戳附近的点云数据

**雷达类型:**
- `kLidarFront` - 前部雷达
- `kLidarBack` - 后部雷达

### 运动控制模块

#### RobotBody 类
机器人本体控制接口。

```python
robot_body = agibot_gdk.RobotBody()
```

**方法:**
- `get_state("body_joint_states")` - 获取全身关节状态
- `get_whole_body_status()` - 获取全身状态
- `get_end_state("end_state")` - 获取末端执行器状态
- `direct_move(key, action)` - 控制末端执行器直接运动

#### MotionControl 类
运动控制高级功能接口。

```python
motion_control = agibot_gdk.MotionControl()
```

**方法:**
- `get_motion_control_status()` - 获取运动控制状态
- `joint_control_request(request)` - 全身关节控制

### 导航与建图模块

#### Slam 类
SLAM（同时定位与地图构建）接口。

```python
slam = agibot_gdk.Slam()
```

**方法:**
- `get_slam_state()` - 获取SLAM状态
- `start_mapping()` - 开始建图
- `stop_mapping()` - 停止建图
- `get_odom_info()` - 获取里程计信息

#### Pnc 类
路径规划与导航控制接口。

```python
pnc = agibot_gdk.Pnc()
```

**方法:**
- `get_task_state()` - 获取任务状态
- `normal_navi(target)` - 执行正常导航
- `cancel_task()` - 取消任务
- `pause_task()` - 暂停任务
- `resume_task()` - 恢复任务

#### Map 类
地图管理接口。

```python
map_manager = agibot_gdk.Map()
```

**方法:**
- `get_map(map_id)` - 获取指定地图信息
- `get_curr_map()` - 获取当前地图
- `get_all_map()` - 获取所有地图列表
- `switch_map(map_id)` - 切换地图
- `remove_map(map_id)` - 删除地图

## 消息类型

支持所有通过 Protocol Buffers 定义的消息类型。使用前需要先注册消息描述符：

```python
# 注册消息类型
node.register_message(MyMessageType.DESCRIPTOR.file)
```

## 错误处理

```python
try:
    response = client.call(request, timeout_ms=1000)
except Exception as e:
    print(f"服务调用失败: {e}")
```

## 性能优化建议

1. **QoS 配置**: 根据应用场景选择合适的 QoS 参数
2. **消息大小**: 避免发送过大的消息，考虑消息分片
3. **回调函数**: 保持回调函数简洁，避免阻塞操作
4. **内存管理**: 及时释放不需要的对象

## 故障排除

### 常见问题

1. **编译错误**: 确保安装了所有依赖库和正确的编译器版本
2. **导入错误**: 检查 Python 路径和包安装状态
3. **连接超时**: 检查网络配置和防火墙设置
4. **消息丢失**: 调整 QoS 参数，特别是可靠性设置

