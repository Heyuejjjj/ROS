## 📂 Project Structure
```
.
├── CMakeLists.txt
├── demo_pub.cpp      # Publisher
├── demo_sub.cpp      # Subscriber
├── exampledata.hpp   # Data Type Header
└── exampledata.cpp   # Data Type Impl
```
###  1.🛠️ Build & Run
#### 1. cyclonedds (C)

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

#### 2. cyclonedds-cxx (C++)

```bash
cd ~/testdds
git clone https://github.com/eclipse-cyclonedds/cyclonedds-cxx.git
cd cyclonedds-cxx
git checkout tags/0.10.5
mkdir build && cd build
cmake -DCMAKE_INSTALL_PREFIX="$HOME/testdds/cyclonedds/install" -DCMAKE_PREFIX_PATH="$HOME/testdds/cyclonedds/install" ..
cmake --build . --target install
```
### 2. Environment Setup

export CYCLONEDDS_HOME="\$HOME/testdds/cyclonedds/install"
export LD_LIBRARY_PATH=\$LD_LIBRARY_PATH:\$CYCLONEDDS_HOME/lib


### 3. Compilation

mkdir -p build && cd build
cmake -DCMAKE_PREFIX_PATH="\$CYCLONEDDS_HOME" ..
cmake --build . -j6

### 4. Execution
**Terminal 1 (Subscriber):**

./build/demo_sub

**Terminal 2 (Publisher):**

./build/demo_pub
