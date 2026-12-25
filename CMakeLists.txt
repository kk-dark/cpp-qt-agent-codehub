# 声明项目要求的最低 CMake 版本。
cmake_minimum_required(VERSION 3.25)

# 声明项目名称、版本、描述和使用的语言。
project(CodeHub
    VERSION 0.1.0
    DESCRIPTION "C++/Qt/Agent MCP CodeHub"
    LANGUAGES CXX
)

# 统一设置项目使用的 C++ 标准版本。
set(CMAKE_CXX_STANDARD 17)
# 要求编译器必须支持指定的 C++ 标准。
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# 关闭编译器扩展，确保代码使用标准 C++ 语法。
set(CMAKE_CXX_EXTENSIONS OFF)

# 创建只携带公共编译设置的接口目标。
add_library(project_options INTERFACE)
# 要求使用该目标的代码按 C++17 标准编译。
target_compile_features(project_options INTERFACE cxx_std_17)
# 为后续 C++ 目标提供跨编译器的基础警告选项。
target_compile_options(project_options
    INTERFACE
        $<$<CXX_COMPILER_ID:MSVC>:/W4;/utf-8>
        $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall;-Wextra;-Wpedantic>
)
