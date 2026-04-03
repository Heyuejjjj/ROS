## 📂 Project Structure
.
├── CMakeLists.txt
├── demo_pub.cpp      # Publisher
├── demo_sub.cpp      # Subscriber
├── exampledata.hpp   # Data Type Header
└── exampledata.cpp   # Data Type Impl

## 🛠️ Build & Run

### 1. Environment Setup

export CYCLONEDDS_HOME="\$HOME/testdds/cyclonedds/install"
export LD_LIBRARY_PATH=\$LD_LIBRARY_PATH:\$CYCLONEDDS_HOME/lib


### 2. Compilation

mkdir -p build && cd build
cmake -DCMAKE_PREFIX_PATH="\$CYCLONEDDS_HOME" ..
cmake --build . -j6

### 3. Execution
**Terminal 1 (Subscriber):**

./build/demo_sub

**Terminal 2 (Publisher):**

./build/demo_pub
