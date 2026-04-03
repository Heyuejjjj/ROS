cmake_minimum_required(VERSION 3.16)
project(cyclondds LANGUAGES CXX)

find_package(CycloneDDS-CXX REQUIRED)
find_package(CycloneDDS REQUIRED)
find_package(iceoryx_binding_c REQUIRED)

add_library(demo_types SHARED
  exampledata.cpp
)
target_include_directories(demo_types PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(demo_types PUBLIC CycloneDDS-CXX::ddscxx CycloneDDS::ddsc)

# 两个可执行文件
add_executable(demo_pub demo_pub.cpp)
add_executable(demo_sub demo_sub.cpp)

target_link_libraries(demo_pub PRIVATE demo_types)
target_link_libraries(demo_sub PRIVATE demo_types)

set_property(TARGET demo_pub demo_sub PROPERTY CXX_STANDARD 11)
