# Native Cyclone DDS to ROS 2 Bridge (`my_bridge_pkg`)

本项目是一个成功的演示工程，实现了 **纯原生 Cyclone DDS C++ 程序** 与 **ROS 2 (Humble)** 之间的无缝数据通信。
本项目旨在通过理论与实践结合的方式，探索在不同 DDS QoS（服务质量）配置下，ROS 2 与原生 DDS 通信的行为差异。
本项目包含了一套基于 原生 Eclipse Cyclone DDS (C++) 作为发布端，ROS 2 (rclcpp) 作为订阅端的混合通信代码，并针对自动驾驶/机器人等实时场景提供了工程上的 QoS 调优思路。

---

## 📁 核心目录结构

```text
~/vscode/test_project/
├── cyclonedds.xml               # (可选) 用于底层网络和报错追踪的调试配置文件
├── README.md
└── src
    └── my_bridge_pkg
        ├── CMakeLists.txt
        ├── package.xml
        ├── idl
        │   └── String.idl 
        │   └── CustomData.idl 
        ├── include
        │   └── my_bridge_pkg
        └── src
            ├── dds_publish.cpp  # 原生 Cyclone DDS C++ 发布者代码
            ├── ros2_subscriber.cpp # ROS 2 订阅者代码
            ├── String.cpp       # 由 idlc 自动生成的 C++ 源文件
            └── String.hpp       # 由 idlc 自动生成的 C++ 头文件
            ├── CustomData.cpp       # 由 idlc 自动生成的 C++ 源文件
            └── CustomData.hpp       # 由 idlc 自动生成的 C++ 头文件
      └── my_custom_msgs
            ├── CMakeLists.txt
            ├── package.xml
            ├── include
            └── src
            └── msg
               ├── CustomData.msg 
                
```
## 🛠️ 环境与背景
为了展示在不同 QoS 配置下的通信行为差异，我们设计了一个简化的实时场景：一个发布节点持续发送消息（模拟传感器数据或控制指令），一个订阅节点接收处理。订阅节点记录收到消息的序号和时间戳，计算每条消息延迟，并统计丢失的序号数量。使用 ros2 topic hz 辅助观察频率。多个实验分别运行30秒，收集数据。
操作系统: Ubuntu 22.04
ROS 2 版本: Humble
DDS 实现:  Cyclone DDS / rmw_cyclonedds_cpp
网络环境:
Baseline: 本地环回（无网络丢包）
恶劣环境: 使用 Linux tc 工具模拟了 5% 随机丢包、100ms 延迟的网络环境。
测试数据: 使用自定义 IDL 消息，包含整数序列号 (seq) 和时间戳 (stamp)，消息大小256 bytes，正常发布频率 50 Hz (20ms/次)。
## 原生 DDS 与 ROS 2 通信完整指南

### 版本对齐对照表

| 组件 | 所需版本 | 检查命令 |
|------|---------|---------|
| ROS 2 Humble | 2022年5月发布 | `ros2 --version` |
| CycloneDDS | 0.10.5 | `cyclonedds --version` |
| CycloneDDS-CXX | 0.10.5 | 编译时指定 |
| idlc 工具 | 0.10.5 | `idlc --version` |

---

## 第一步：下载并编译依赖库 (版本 0.10.5)

### 1. 编译 cyclonedds (C语言核心库)

```bash
cd ~
mkdir testdds & cd testdds
git clone https://github.com/eclipse-cyclonedds/cyclonedds.git
cd cyclonedds
git checkout tags/0.10.5
mkdir build install && cd build
cmake .. -DCMAKE_INSTALL_PREFIX=../install
cmake --build . --target install
```

### 2. 编译 cyclonedds-cxx (C++语言核心库)

```bash
cd ~/testdds
git clone https://github.com/eclipse-cyclonedds/cyclonedds-cxx.git
cd cyclonedds-cxx
git checkout tags/0.10.5
mkdir build && cd build
cmake -DCMAKE_INSTALL_PREFIX="$HOME/testdds/cyclonedds/install" -DCMAKE_PREFIX_PATH="$HOME/testdds/cyclonedds/install" ..
cmake --build . --target install
```
# 第二步：编写并编译 IDL 文件

### 1. 编写 String.idl
在 `src/my_bridge_pkg/idl/String.idl` 中编写
```idl
module std_msgs {
  module msg {
    module dds_ {
      @final
      struct String_ {
        string data;
      };
    };
  };
};
```
在 `src/my_bridge_pkg/idl/CustomData.idl` 中编写
```idl
// 1. 展开 ROS 2 的 builtin_interfaces/Time 定义
module builtin_interfaces {
  module msg {
    module dds_ {
        @final
      struct Time_ {
        long sec;               // 对应 ROS 2 的 int32
        unsigned long nanosec;  // 对应 ROS 2 的 uint32
      };
    };
  };
};
// 2. 展开 ROS 2 的 std_msgs/Header 定义
module std_msgs {
  module msg {
    module dds_ {
        @final
      struct Header_ {
        builtin_interfaces::msg::dds_::Time_ stamp;
        string frame_id;        // 对应 ROS 2 的 string
      };
    };
  };
};

module  my_custom_msgs{
    module msg {
        module dds_ {
            @final
            struct CustomData_{
                std_msgs::msg::dds_::Header_ header; 
                unsigned long seq;
                octet payload[256];
            };
        };
    };
};

```
### 2. 使用 idlc 编译生成 C++ 代码
运行你自己编译的 idlc 工具，将 IDL 转换为 C++ 头文件和源文件：

```bash
cd ~/vscode/test_project/src/my_bridge_pkg/src
$HOME/testdds/cyclonedds/install/bin/idlc -l cxx ../idl/String.idl
$HOME/testdds/cyclonedds/install/bin/idlc -l cxx ../idl/CustomData.idl
```
# 🚀 第三步：编译 ROS 2 工作空间

```bash
cd ~/vscode/test_project
# 指定原生 DDS 的安装路径给 CMake
export CYCLONEDDS_HOME="$HOME/testdds/cyclonedds/install"
export CMAKE_PREFIX_PATH="$CYCLONEDDS_HOME:$CMAKE_PREFIX_PATH"

# 编译 ROS 2 包
colcon build --packages-select my_custom_msgs
colcon build --packages-select my_bridge_pkg --symlink-install
```
# 🏃‍♂️ 第四步：运行与验证


终端 1：运行 ROS 2 订阅者 (Subscriber)
此终端使用纯净的 ROS 2 环境。

```bash
cd ~/vscode/test_project
source install/setup.bash
# 强制 ROS 2 使用 CycloneDDS
export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp
ros2 run my_bridge_pkg ros2_subscriber
```
终端 2：运行 Native DDS 发布者 (Publisher)
此终端需要加载我们自己编译的 C++ 动态链接库。

```bash
cd ~/vscode/test_project
source install/setup.bash
# 仅在此终端加载自定义的原生 DDS 动态库
export CYCLONEDDS_HOME="$HOME/testdds/cyclonedds/install"
export LD_LIBRARY_PATH="$CYCLONEDDS_HOME/lib:$LD_LIBRARY_PATH"
ros2 run my_bridge_pkg dds_publish
```
# 🐛 评价 ROS 2 通信性能
ros2 topic delay /dds_to_ros_topic：计算发布到订阅端的延迟（需要消息类型含 Header 并使用其时间戳）
ros2 topic bw /dds_to_ros_topic：测量指定话题的数据带宽（Bytes/s）
ros2 topic hz /dds_to_ros_topic：测量并输出指定话题的发布频率（Hz）
## ROS 2 QoS Qos策略实验与实时性能分析
### 实验1：可靠性 (Reliability) 对数据丢失和延迟的影响
##### 设置：
发布者分别以 Reliable 和 Best Effort 两种QoS发布，其他为默认参数，订阅者对应QoS接收。网络模拟5%丢包。
| QoS 策略 | Lost Packet | 丢包率 | 最小延迟 | 最大延迟 | 频率 |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **BEST_EFFORT** | 26 | 5.2% | 100.14ms | 100.61ms | 49.64 Hz |
| **RELIABLE** | 0 | 0.0% | 100.18ms | 281.94ms | 49.55 Hz |
##### 结果：
Reliable 确保0丢包，部分消息重传导致延迟变大为280ms；Best Effort 会有约5%丢包，平均延迟始终维持在100ms左右，因为不等待重传。丢失的消息序号基本均匀分布，订阅者没有停顿现象。可靠模式有效避免了数据丢失，但是付出代价是延迟和抖动变大。这在实时控制中可能是不利的：宁可丢帧也要新帧及时。然而在关键命令传输中，可靠模式保证不丢是必要的。Reliable适合要求不丢的低频关键数据，Best Effort适合高频数据流。
### 实验2：设置：发布者固定50Hz、Reliable、Depth=50，改变订阅者depth。订阅者一开始正常消费，然后故意让订阅者处理变慢。
| QoS 策略 | Lost Packet | 丢包率 | 最小延迟 | 最大延迟 | 频率 |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **depth=50** | 0 | 0% | 0.29ms | 38.81ms | 49.42 Hz |
| **depth=5** | 0 | 0% | 0.44ms | 30.92ms | 49.40 Hz |
| **depth=1** | 1 | 0% | 0.21s | 18.73s | 49.4 Hz |
##### 结果：
延迟-丢包权衡：在订阅者处理消息性能不够的情况下，大depth会导致消息的堆积，延迟时间呈现线性增长。小depth会丢弃消息，丢包后延迟时间回到最小延迟左右，从而有效缓解了延迟的情况。在实时系统中，更倾向于小depth。
### 实验3：持久性 (Durability - Transient Local) 历史传递
##### 设置：
发布者QoS设置 Durability=TransientLocal，Depth=10，持续发布数据。启动发布5秒后才启动订阅者（QoS也设TransientLocal，Depth=10）。对比该订阅者与一个Volatile订阅者收到的第一批数据。
##### 结果：
Transient Local 订阅者能收到加入前的历史数据。
##### 分析：
非常适合低频且重要的状态更新（如静态 TF 树、全局地图、状态机模式）。新节点随时加入都能立即获取当前状态，而无需等待下一次发布。
### 实验4：截止时间 (Deadline) 失约检测
##### 设置：
双方约定 Deadline = 0.1s (100ms)。正常 50Hz 发送。然后让发布者每隔一段时间暂停 0.5s，观察超时事件回调
##### 结果：
在发布暂停期间，订阅端并无新消息，但约 暂停后后其 QoS 事件回调被精准调用，打印 "requested deadline missed"。30 秒内暂停 3 次，订阅端准确记录 3 次。
##### 分析：
Deadline 是保障系统安全（Failsafe）的利器。通过它，通信层的问题被转化为应用逻辑可感知的信号（例如：底盘超过 100ms 没收到控制指令，立刻触发急停）。注：需为网络抖动预留一定裕度。
### 实验5：活跃度 (Liveliness) 存活宣告
##### 设置：
Liveliness = ManualByTopic, Lease Duration = 0.5s。模拟发布者进程仍在运行，但逻辑卡死不调用 publish()。
##### 结果：
停止发布后，订阅者在最后一条消息到达的 0.5s 之后，成功触发了 Liveliness changed 回调，记录发布者失去存活状态。
##### 分析：
对于偶尔才发一次数据的非周期性话题（如事件报警），Deadline 不适用。此时利用 Liveliness 配合 ManualByTopic 可以充当完美的心跳（Heartbeat）检测机制。