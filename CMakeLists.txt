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

# 启用 CTest 并提供 BUILD_TESTING 选项控制测试构建。
include(CTest)

# 查找应用入口使用的 Qt 5 Core 模块。
find_package(Qt5 5.15 REQUIRED COMPONENTS Core)

# 创建不依赖 Qt 或外部实现的纯 C++ Domain 静态库。
add_library(domain STATIC
    src/domain/domain.cpp
    src/domain/document.cpp
    src/domain/file_path.cpp
    src/domain/result.cpp
    src/domain/use_cases/open_document.cpp
)
# 暴露 Domain 公共头文件所在的源码目录给使用者。
target_include_directories(domain
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)
# 将公共编译设置应用到 Domain 目标。
target_link_libraries(domain
    PRIVATE
        project_options
)

# 创建最小应用程序目标并接入 Qt 入口源文件。
add_executable(codehub_app
    src/app/main.cpp
)
# 将公共编译设置、Domain 库和 Qt Core 以私有依赖链接到应用程序。
target_link_libraries(codehub_app
    PRIVATE
        project_options
        domain
        Qt5::Core
)

# 在 Windows 构建目录中复制应用运行所需的 Qt Core 动态库。
if(WIN32)
    # 构建完成后将 Qt Core 放到可执行文件旁，便于直接启动最小应用。
    add_custom_command(TARGET codehub_app POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:Qt5::Core>
            $<TARGET_FILE_DIR:codehub_app>
        VERBATIM
    )
endif()

# 仅在启用测试时创建 Domain 单元测试目标。
if(BUILD_TESTING)
    # 为每个 Domain 模块创建独立的纯 C++ 单元测试目标，保持源码和测试文件可追溯。
    add_executable(domain_file_path_test
        test/unit/domain/entities/file_path_test.cpp
    )
    add_executable(domain_document_test
        test/unit/domain/entities/document_test.cpp
    )
    add_executable(domain_result_test
        test/unit/domain/entities/result_test.cpp
    )
    add_executable(domain_file_storage_test
        test/unit/domain/ports/file_storage_test.cpp
    )
    add_executable(domain_open_document_test
        test/unit/domain/use_cases/open_document_test.cpp
    )

    # 统一为 Domain 单元测试目标应用项目编译选项并链接被测库。
    foreach(test_target IN ITEMS
        domain_file_path_test
        domain_document_test
        domain_result_test
        domain_file_storage_test
        domain_open_document_test
    )
        target_link_libraries(${test_target}
            PRIVATE
                project_options
                domain
        )
    endforeach()

    # 为每个被测模块注册可直接定位失败来源的 CTest 用例。
    add_test(NAME unit_domain_file_path COMMAND domain_file_path_test)
    add_test(NAME unit_domain_document COMMAND domain_document_test)
    add_test(NAME unit_domain_result COMMAND domain_result_test)
    add_test(NAME unit_domain_file_storage COMMAND domain_file_storage_test)
    add_test(NAME unit_domain_open_document COMMAND domain_open_document_test)
endif()
