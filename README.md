# Native Cyclone DDS to ROS 2 Bridge (`my_bridge_pkg`)

本项目是一个成功的演示工程，实现了 **纯原生 Cyclone DDS C++ 程序** 与 **ROS 2 (Humble)** 之间的无缝数据通信。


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
        │   └── String.idl       # 原生 DDS 使用的 IDL 定义文件
        ├── include
        │   └── my_bridge_pkg
        └── src
            ├── dds_publish.cpp  # 原生 Cyclone DDS C++ 发布者代码
            ├── ros2_subscriber.cpp # ROS 2 订阅者代码
            ├── String.cpp       # 由 idlc 自动生成的 C++ 源文件
            └── String.hpp       # 由 idlc 自动生成的 C++ 头文件

```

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
### 2. 使用 idlc 编译生成 C++ 代码
运行你自己编译的 idlc 工具，将 IDL 转换为 C++ 头文件和源文件：

```bash
cd ~/vscode/test_project/src/my_bridge_pkg/src
$HOME/testdds/cyclonedds/install/bin/idlc -l c++ /../idl/String.idl
```
# 🚀 第三步：编译 ROS 2 工作空间

```bash
cd ~/vscode/test_project
# 指定原生 DDS 的安装路径给 CMake
export CYCLONEDDS_HOME="$HOME/testdds/cyclonedds/install"
export CMAKE_PREFIX_PATH="$CYCLONEDDS_HOME:$CMAKE_PREFIX_PATH"

# 编译 ROS 2 包
colcon build --packages-select my_bridge_pkg
```
# 🏃‍♂️ 第四步：运行与验证


终端 1：运行 ROS 2 订阅者 (Subscriber)
此终端使用纯净的 ROS 2 环境。

```bash
cd ~/vscode/test_project
source /opt/ros/humble/setup.bash
source install/setup.bash
# 强制 ROS 2 使用 CycloneDDS
export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp
ros2 run my_bridge_pkg ros2_subscriber
```
终端 2：运行 Native DDS 发布者 (Publisher)
此终端需要加载我们自己编译的 C++ 动态链接库。

```bash
cd ~/vscode/test_project
source /opt/ros/humble/setup.bash
source install/setup.bash
# 仅在此终端加载自定义的原生 DDS 动态库
export CYCLONEDDS_HOME="$HOME/testdds/cyclonedds/install"
export LD_LIBRARY_PATH="$CYCLONEDDS_HOME/lib:$LD_LIBRARY_PATH"
ros2 run my_bridge_pkg dds_publish
```
# 🐛 进阶调试技巧 (Troubleshooting)
如果日后更改了 IDL 类型导致通信失败（例如只发现不通信），可以通过开启底层日志来排查：

在项目根目录创建 cyclonedds.xml 并配置 
```xml
<Verbosity>finest</Verbosity>：
<CycloneDDS>
  <Domain>
    <Verbosity>finest</Verbosity>
  </Domain>
</CycloneDDS>
```
运行节点前导入环境变量：

```bash
export CYCLONEDDS_URI="file://$PWD/cyclonedds.xml"
#在生成的 cyclonedds_debug.log 中搜索关键报错信息：
grep -a -iE -C 3 "incompatible|typehash|assignability" cyclonedds_debug.log
```

