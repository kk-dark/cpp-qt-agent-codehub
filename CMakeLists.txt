# 使用仓库约定的 CMake 基线。
cmake_minimum_required(VERSION 3.25)
# 定义 C++ 文件操作服务工程。
project(CodeHub VERSION 0.1.0 DESCRIPTION "MCP file operations" LANGUAGES CXX)

# 禁用编译器专属语言扩展。
set(CMAKE_CXX_EXTENSIONS OFF)
# 为各目标共享编译要求。
add_library(project_options INTERFACE)
# 要求标准 C++17。
target_compile_features(project_options INTERFACE cxx_std_17)
# 启用编译警告并统一 MSVC 源码编码。
target_compile_options(project_options INTERFACE
    "$<$<CXX_COMPILER_ID:MSVC>:/W4;/utf-8>"
    "$<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall;-Wextra;-Wpedantic>"
)
# 使用 Qt Core 提供 JSON 和进程支持。
find_package(Qt5 5.15 REQUIRED COMPONENTS Core)

# 纯 C++ 会话通过存储端口访问文件。
add_library(domain STATIC src/domain/document_session.cpp)
# 使用项目级编译规则。
target_link_libraries(domain PRIVATE project_options)
# 公开 Domain 头文件所在的源目录。
target_include_directories(domain PUBLIC src)

# 构建通过标准输入输出通信的 MCP 服务。
add_executable(codehub_mcp
    src/app/main.cpp
    src/infrastructure/local_store.cpp
    src/presentation/mcp_server.cpp
)
# 服务不依赖图形界面。
target_link_libraries(codehub_mcp PRIVATE project_options domain Qt5::Core)
# 在 Windows 构建目录中放置服务依赖的 Qt 动态库。
if(WIN32)
    # 从当前配置的 Qt 安装目录复制运行时，避免依赖开发机的 PATH 顺序。
    add_custom_command(TARGET codehub_mcp POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:Qt5::Core> $<TARGET_FILE_DIR:codehub_mcp>
        VERBATIM
    )
# 结束 Windows 运行时配置。
endif()

# 允许在生产构建中关闭测试。
include(CTest)
# 仅在启用测试时引入测试框架。
if(BUILD_TESTING)
    # 使用与应用相同版本的 Qt Test。
    find_package(Qt5 5.15 REQUIRED COMPONENTS Test)
    # 独立客户端只通过标准输入输出调用服务。
    add_executable(mcp_file_test test/integration/mcp_file_test.cpp)
    # 对含 Q_OBJECT 的测试目标启用 Qt 自动处理。
    set_target_properties(mcp_file_test PROPERTIES AUTOMOC ON AUTOUIC ON AUTORCC ON)
    # 测试客户端不链接服务端实现。
    target_link_libraries(mcp_file_test PRIVATE project_options Qt5::Core Qt5::Test)
    # 单独构建测试目标时也要生成被测程序。
    add_dependencies(mcp_file_test codehub_mcp)
    # 注册跨进程的文件操作测试。
    add_test(NAME mcp_file_operations COMMAND mcp_file_test)
    # 由生成器解析服务路径，限制测试进程最长运行时间。
    set_tests_properties(mcp_file_operations PROPERTIES
        ENVIRONMENT "CODEHUB_MCP=$<TARGET_FILE:codehub_mcp>" TIMEOUT 30
    )
    # 测试与服务共享构建目录内的 Qt Core。
    if(WIN32)
        # 为测试客户端补充当前配置对应的 Qt Test 动态库。
        add_custom_command(TARGET mcp_file_test POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                $<TARGET_FILE:Qt5::Test> $<TARGET_FILE_DIR:mcp_file_test>
            VERBATIM
        )
    # 结束 Windows 运行时配置。
    endif()
# 结束测试配置。
endif()
