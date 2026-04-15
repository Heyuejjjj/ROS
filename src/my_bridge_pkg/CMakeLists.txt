cmake_minimum_required(VERSION 3.8)
project(my_bridge_pkg)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(CycloneDDS-CXX REQUIRED)
find_package(CycloneDDS REQUIRED)
find_package(iceoryx_binding_c REQUIRED)
find_package(my_custom_msgs REQUIRED)  
add_library(String_types SHARED
  src/String.cpp
)
add_library(Sensor_types SHARED
  src/CustomData.cpp
)
target_include_directories(String_types PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(String_types PUBLIC CycloneDDS-CXX::ddscxx CycloneDDS::ddsc)
target_include_directories(Sensor_types PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(Sensor_types PUBLIC CycloneDDS-CXX::ddscxx CycloneDDS::ddsc)

# 可执行文件
add_executable(dds_publish src/dds_publish.cpp)

add_executable(ros2_subscriber src/ros2_subscriber.cpp)

target_link_libraries(dds_publish PRIVATE String_types)
target_link_libraries(dds_publish PRIVATE Sensor_types)

ament_target_dependencies(ros2_subscriber 
  rclcpp 
  std_msgs
  my_custom_msgs
)

# 设置C++标准
set_target_properties(dds_publish PROPERTIES
  CXX_STANDARD 17
  CXX_STANDARD_REQUIRED ON
)

set_target_properties(ros2_subscriber PROPERTIES
  CXX_STANDARD 17  
  CXX_STANDARD_REQUIRED ON
)
if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

install(TARGETS
  dds_publish
  ros2_subscriber
  DESTINATION lib/${PROJECT_NAME}
)

install(TARGETS
  String_types
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin
)
ament_package()
