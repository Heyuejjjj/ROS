# ROS2 Publisher/Subscriber 示例项目

这是一个 ROS2 发布者/订阅者示例项目，支持 C++ 和 Python 两种实现，演示了如何使用 CycloneDDS 作为中间件进行节点间通信。

## 📁 项目结构

```
ROS/
├── src/
│   ├── example/           # C++ 版本
│   │   ├── CMakeLists.txt
│   │   ├── package.xml
│   │   └── src/
│   │       ├── pub.cpp    # 发布者
│   │       └── sub.cpp    # 订阅者
│   └── example_py/        # Python 版本
│       ├── setup.py
│       ├── setup.cfg
│       ├── package.xml
│       └── example_py/
│           ├── pub.py     # 发布者
│           └── sub.py     # 订阅者
└── README.md
```

## 🔧 环境要求

- ROS2 (Humble/Foxy/Galactic/Iron/Jazzy 等)
- Ubuntu 20.04/22.04 或其他 Linux 发行版
- CycloneDDS RMW 实现

## 🚀 安装 CycloneDDS

### 为什么需要 CycloneDDS？

ROS2 使用 DDS (Data Distribution Service) 中间件来实现节点间的通信。CycloneDDS 是一个高性能的开源 DDS 实现，具有以下优点：
- 低延迟和高吞吐量
- 优秀的实时性能
- 轻量级，资源占用少
- 良好的互操作性

### 安装步骤

#### 1. 更新软件包列表

```bash
sudo apt update
```

#### 2. 安装 CycloneDDS RMW 实现

根据你的 ROS2 发行版，运行相应的命令：

**ROS2 Humble (Ubuntu 22.04):**
```bash
sudo apt install ros-humble-rmw-cyclonedds-cpp ros-humble-cyclonedds
```

#### 3. 验证安装

安装完成后，验证 CycloneDDS 是否可用：

```bash
# 检查 RMW 实现是否已安装
ros2 run rmw_cyclonedds_cpp rmw_implementation_discovery

# 应该看到类似输出：rmw_cyclonedds_cpp
```

#### 4. 设置 RMW 实现

有两种方式设置 CycloneDDS 作为默认 RMW 实现：

**方式 A: 临时设置（仅当前终端有效）**
```bash
export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp
```

**方式 B: 永久设置（添加到 ~/.bashrc）**
```bash
echo "export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp" >> ~/.bashrc
source ~/.bashrc
```

#### 5. 验证配置

确认当前使用的 RMW 实现：

```bash
echo $RMW_IMPLEMENTATION
```

应该输出：`rmw_cyclonedds_cpp`

## 📦 编译项目

### 1. 进入工作空间

```bash
cd ~/project/ROS
```

### 2. 安装依赖

```bash
rosdep install --from-paths src --ignore-src -r -y
```

### 3. 编译项目

```bash
colcon build --packages-select example example_py
```

### 4. 激活工作空间

```bash
source install/setup.bash
```

## 🎮 运行节点

### Python 版本（推荐）

#### 终端 1 - 启动发布者 (Node1)
```bash
source ~/project/ROS/install/setup.bash
ros2 run example_py node1
```

**预期输出：**
```
[INFO] [cyclone_publisher]: Published: Hello from Cyclone DDS at 1712434567.123456
[INFO] [cyclone_publisher]: Published: Hello from Cyclone DDS at 1712434567.223456
...
```

#### 终端 2 - 启动订阅者 (Node2)
```bash
source ~/project/ROS/install/setup.bash
ros2 run example_py node2
```

**预期输出：**
```
[INFO] [cyclone_subscriber]: Received: Hello from Cyclone DDS at 1712434567.123456
[INFO] [cyclone_subscriber]: Received: Hello from Cyclone DDS at 1712434567.223456
...
```

## 🔍 故障排查

### 问题 1: 错误 "RMW implementation not installed"

**错误信息：**
```
Error getting RMW implementation identifier / RMW implementation not installed
(expected identifier of 'rmw_cyclonedds_cpp'), with error message 
'failed to load shared library 'librmw_cyclonedds_cpp.so'
```

**解决方案：**
按照上面的 "安装 CycloneDDS" 部分重新安装相关软件包。

### 问题 2: Node2 收不到 Node1 的数据

**可能原因和解决方案：**

1. **RMW 实现不匹配**
   ```bash
   # 确保两个终端使用相同的 RMW 实现
   echo $RMW_IMPLEMENTATION
   ```

2. **ROS 域 ID 不匹配**
   ```bash
   # 确保两个终端在同一个 ROS 域中
   echo $ROS_DOMAIN_ID
   # 如果输出不同，设置相同的值（默认是 0）
   export ROS_DOMAIN_ID=0
   ```

3. **防火墙阻止通信**
   ```bash
   # CycloneDDS 使用 UDP 多播，可能需要开放防火墙
   sudo ufw allow 7400/udp  # CycloneDDS 默认端口
   # 或者临时关闭防火墙测试
   sudo ufw disable
   ```

4. **节点启动顺序**
   - 建议先启动订阅者 (Node2)，再启动发布者 (Node1)
   - 虽然 ROS2 通常能自动发现，但这个顺序更可靠

### 问题 3: 如何查看可用的 RMW 实现？

```bash
# 查看所有已安装的 RMW 实现
ros2 run rmw_implementation_discovery

# 常见的输出可能包括：
# rmw_cyclonedds_cpp
# rmw_fastrtps_cpp
# rmw_connextdds
```

### 问题 4: 如何切换到其他 RMW 实现？

```bash
# 切换到 FastDDS
export RMW_IMPLEMENTATION=rmw_fastrtps_cpp

# 切换回 CycloneDDS
export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp

# 取消设置（使用系统默认）
unset RMW_IMPLEMENTATION
```

## 📚 关于 DDS 中间件

### DDS 简介

DDS (Data Distribution Service) 是一个以数据为中心的发布-订阅中间件标准，用于分布式系统中的实时数据通信。

### ROS2 中的 RMW 层

ROS2 通过 RMW (ROS Middleware) 接口抽象了不同的 DDS 实现：

```
应用层 (你的节点代码)
    ↓
RCL (ROS Client Library)
    ↓
RMW Interface (统一接口)
    ↓
DDS Implementations (CycloneDDS, FastDDS, etc.)
    ↓
网络传输 (UDP/TCP)
```

### 主要 DDS 实现对比

| 实现方案 | 优点 | 缺点 | 适用场景 |
|---------|------|------|---------|
| **CycloneDDS** | 轻量级、低延迟、开源 | 较新，生态相对较少 | 实时系统、嵌入式设备 |
| **FastDDS** | 功能丰富、稳定、文档完善 | 资源占用稍大 | 通用场景、商业项目 |
| **Connext DDS** | 功能最全、性能最好 | 商业软件、需要授权 | 高性能需求、企业级应用 |

### 如何选择 DDS 实现？

- **CycloneDDS**: 适合资源受限的环境、需要低延迟的场景
- **FastDDS**: 适合大多数通用场景、需要稳定性和丰富功能
- **Connext DDS**: 适合需要高性能和完整功能的企业级应用

## 📖 更多资源

- [CycloneDDS 官方文档](https://cyclonedds.io/)
- [ROS2 官方文档](https://docs.ros.org/)
- [RMW 实现对比](https://docs.ros.org/en/humble/How-To-Guides/Working-with-multiple-RMW-implementations.html)

## 🤝 贡献

欢迎提交 Issue 和 Pull Request 来改进这个项目！

## 📝 许可证

本项目仅供学习和参考使用。
