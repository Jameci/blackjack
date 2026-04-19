# 指定最低cmake版本
cmake_minimum_required(VERSION 3.16)
# 项目名称：blackjack
project(blackjack)

# 设定c++版本：17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 生成可执行文件
add_executable(blackjack
    src/main.cpp
    src/dealer_resolver.cpp
)

# 告知头文件目录
target_include_directories(blackjack PRIVATE include)

# cmake -S . -B build 指定编译目录并下载相关依赖 
# cmake --build build 真正开始编译输出，输出的可执行文件名字是add_executable里的名字