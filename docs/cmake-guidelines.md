# CMake 编码规范

本文约定 C++/Qt 项目的 CMake 编写方式，基于 [Modern CMake](https://cliutils.gitlab.io/modern-cmake/) 的目标优先原则，并适配本项目的 C++17、Qt 5.15.2 和 CMake 3.25 基线。

## 1. 基本原则

- CMake 文件描述目标、目标属性和目标之间的依赖关系。
- 优先使用 `target_*` 命令，避免通过全局变量隐藏依赖。
- 每个目标只声明自己需要的源文件、头文件、编译选项、包含目录和链接库。
- 构建目录必须放在源码目录之外，禁止把生成文件提交到仓库。
- CMake 配置应可在干净目录中重复执行。
- 公共构建选项必须有明确名称、默认值和用途说明。
- 每条 CMake 语句都必须配有简短注释，说明它创建了什么、配置了什么或解决了什么依赖。连续参数属于同一条语句时，只需在语句前写一条注释。

## 2. 最小顶层文件

顶层 `CMakeLists.txt` 至少声明 CMake 版本、项目名称、语言和版本：

```cmake
# 声明项目要求的最低 CMake 版本。
cmake_minimum_required(VERSION 3.25)

# 声明项目名称、版本、描述和使用的语言。
project(HubTemplate
    VERSION 1.0.0
    DESCRIPTION "C++/Qt project"
    LANGUAGES CXX
)
```

`cmake_minimum_required()` 必须写在文件开头。项目版本应与发布版本或公共库版本保持一致。

## 3. C++ 标准

项目必须显式启用 C++17：

```cmake
# 关闭编译器扩展，确保代码使用标准 C++ 语法。
set(CMAKE_CXX_EXTENSIONS OFF)

# 创建只携带公共编译设置的接口目标。
add_library(project_options INTERFACE)
# 要求使用该目标的代码按 C++17 标准编译。
target_compile_features(project_options INTERFACE cxx_std_17)
```

目标级别的 `target_compile_features()` 优先于修改全局 `CMAKE_CXX_STANDARD`。如果项目需要统一设置，也必须同时设置：

```cmake
# 统一设置项目使用的 C++ 标准版本。
set(CMAKE_CXX_STANDARD 17)
# 要求编译器必须支持指定的 C++ 标准。
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# 禁止启用编译器额外提供的语言扩展。
set(CMAKE_CXX_EXTENSIONS OFF)
```

禁止依赖编译器默认标准，禁止在单个源文件中偷偷提高语言标准。

## 4. 目标优先

每个可执行文件和库都必须是明确的 CMake target：

```cmake
# 创建 domain 静态库并列出其实现源文件。
add_library(domain STATIC
    src/domain/order.cpp
    src/domain/order_service.cpp
)

# 创建应用程序并列出入口源文件。
add_executable(app
    src/app/main.cpp
)

# 将 domain 库以私有依赖链接到应用程序。
target_link_libraries(app
    PRIVATE
        domain
)
```

禁止使用无目标归属的全局设置代替目标属性。新代码禁止使用以下旧式写法：

```cmake
# 以下命令会把目录、链接目录、编译定义或链接库设置到全局范围。
# 仅用于展示禁止的旧式写法，不得在新代码中使用。
include_directories(...)
link_directories(...)
add_definitions(...)
link_libraries(...)
```

对应写法应使用 `target_include_directories()`、`target_link_options()`、`target_compile_definitions()` 和 `target_link_libraries()`。

## 5. 依赖可见性

`PUBLIC`、`PRIVATE` 和 `INTERFACE` 必须准确表达依赖是否传递给使用者：

| 关键字 | 含义 | 使用场景 |
| --- | --- | --- |
| `PRIVATE` | 只供当前目标使用 | 实现文件依赖、内部库和内部编译选项 |
| `PUBLIC` | 当前目标和使用者都需要 | 公共头文件中出现的类型或库 |
| `INTERFACE` | 当前目标不编译，但使用者需要 | 头文件库、公共编译选项和接口目标 |

示例：

```cmake
# 为 domain 目标声明构建树和安装后的公共头文件目录。
target_include_directories(domain
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# 将 spdlog 作为 domain 的私有链接依赖。
target_link_libraries(domain
    PRIVATE
        spdlog::spdlog
)
```

公共头文件包含某个依赖的头文件时，该依赖通常需要使用 `PUBLIC`。实现文件才使用的依赖应保持 `PRIVATE`。

## 6. 目录和目标组织

推荐让每个模块拥有自己的 `CMakeLists.txt`，由顶层文件统一添加：

```cmake
# 将源代码目录中的 domain 文件夹加入构建。
add_subdirectory(src/domain)
# 将基础设施实现目录加入构建。
add_subdirectory(src/infrastructure)
# 将表示层目录加入构建。
add_subdirectory(src/app)

# 仅在启用测试时加入测试目标。
if(BUILD_TESTING)
    # 将测试目录加入构建。
    add_subdirectory(test)
# 结束测试构建条件。
endif()
```

目录结构与架构边界保持一致：

| 目录 | CMake 职责 |
| --- | --- |
| `src/domain/` | 纯业务目标，不链接 `Qt5::Widgets` 或 `Qt5::Quick` |
| `src/infrastructure/` | 数据库、网络、文件和平台实现 |
| `src/presentation/` | ViewModel、Controller 和数据适配 |
| `src/ui/` | Widgets、QML 和 UI 资源 |
| `src/app/` | 创建目标、组装依赖和启动程序 |
| `test/` | 单元、组件和集成测试目标 |

`presentation` 只做适配，不在 CMake 或代码中复制 Domain 业务规则。目标之间的依赖方向应与 [架构规范](architecture.md) 一致。

## 7. Qt 项目

Qt 5.15.2 项目必须显式查找使用的模块：

```cmake
# 查找 Qt 5.15 的核心、GUI 和 Widgets 模块。
find_package(Qt5 5.15 REQUIRED COMPONENTS Core Gui Widgets)

# 自动运行 Qt 元对象编译器 moc。
set(CMAKE_AUTOMOC ON)
# 自动将 Qt Designer 的 .ui 文件转换为 C++ 源文件。
set(CMAKE_AUTOUIC ON)
# 自动将 Qt 资源文件编译为 C++ 源文件。
set(CMAKE_AUTORCC ON)

# 创建 Qt 应用程序并列出源文件和资源文件。
add_executable(app
    src/app/main.cpp
    src/ui/main_window.cpp
    src/ui/main_window.h
    resources/app.qrc
)

# 将 Qt 模块以私有依赖链接到应用程序。
target_link_libraries(app
    PRIVATE
        Qt5::Core
        Qt5::Gui
        Qt5::Widgets
)
```

规则如下：

- 只查找目标实际使用的 Qt 模块。
- 使用 `Q_OBJECT`、`Q_GADGET`、`Q_NAMESPACE`、`.ui` 或 `.qrc` 时，必须启用相应的自动处理。
- Qt 5.15.2 使用 `Qt5::` 目标，Qt 6 使用 `Qt6::` 目标。两者不能在同一个目标中混用。
- Qt 资源、界面文件和翻译文件必须作为目标输入管理。
- `moc_*.cpp`、`ui_*.h`、`qrc_*.cpp` 等生成文件不得手工添加到源码列表。

## 8. 第三方依赖

优先使用已经安装并提供 CMake imported target 的依赖：

```cmake
# 查找已安装的 spdlog CMake 包。
find_package(spdlog CONFIG REQUIRED)
# 查找已安装的 nlohmann_json CMake 包。
find_package(nlohmann_json CONFIG REQUIRED)

# 将日志库和 JSON 库以私有依赖链接到 domain 目标。
target_link_libraries(domain
    PRIVATE
        spdlog::spdlog
        nlohmann_json::nlohmann_json
)
```

依赖必须记录版本、来源、许可证和引入原因，具体规则见 [技术栈规范](technology-stack.md)。

需要下载构建的依赖使用 `FetchContent` 时，必须固定版本或提交：

```cmake
# 启用 FetchContent 模块，用于下载并构建源码依赖。
include(FetchContent)

# 声明 googletest 的来源和固定版本。
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0
)

# 下载并加入 googletest 构建目标。
FetchContent_MakeAvailable(googletest)
```

禁止使用未固定的分支名、浮动版本或在配置阶段执行任意网络脚本。依赖没有可靠的 CMake target 时，才考虑 `pkg-config` 或手工导入。

## 9. 编译选项和定义

编译选项必须绑定到目标：

```cmake
# 为 app 目标添加按编译器区分的警告选项。
target_compile_options(app
    PRIVATE
        $<$<CXX_COMPILER_ID:MSVC>:/W4>
        $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -Wpedantic>
)

# 为 app 目标定义启用跟踪功能的编译宏。
target_compile_definitions(app
    PRIVATE
        APP_ENABLE_TRACING=1
)
```

禁止在公共头文件中依赖未声明的编译宏。配置项使用 `option()`，并说明默认值：

```cmake
# 声明 AddressSanitizer 选项，默认关闭。
option(ENABLE_ASAN "Enable AddressSanitizer" OFF)

# 仅在用户启用 AddressSanitizer 时配置相关选项。
if(ENABLE_ASAN)
    # 为 app 目标启用 AddressSanitizer 编译选项。
    target_compile_options(app PRIVATE -fsanitize=address -fno-omit-frame-pointer)
    # 为 app 目标链接 AddressSanitizer 运行库。
    target_link_options(app PRIVATE -fsanitize=address)
# 结束 AddressSanitizer 条件。
endif()
```

## 10. 安装和导出

需要作为公共库发布时，必须同时考虑安装路径、头文件、导出目标和包配置：

```cmake
# 加载跨平台安装目录变量。
include(GNUInstallDirs)

# 安装 domain 目标并生成可导出的目标集合。
install(TARGETS domain
    EXPORT HubTemplateTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

# 安装公共头文件目录。
install(DIRECTORY include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

# 安装导出的 CMake 目标文件。
install(EXPORT HubTemplateTargets
    FILE HubTemplateTargets.cmake
    NAMESPACE HubTemplate::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/HubTemplate
)
```

公共库必须保证安装后的头文件仍能找到所有 `PUBLIC` 依赖。应用程序只在确实需要部署时添加安装规则。

## 11. 测试和 CTest

测试目标必须通过 `BUILD_TESTING` 控制，并注册到 CTest：

```cmake
# 启用 CTest 并提供 BUILD_TESTING 选项。
include(CTest)

# 仅在启用测试时加入测试目录。
if(BUILD_TESTING)
    # 将测试目标加入当前构建。
    add_subdirectory(test)
# 结束测试构建条件。
endif()
```

测试目标应链接被测目标和测试框架，不复制生产代码源文件列表。测试目录与 `src/` 同级，具体结构和命名见 [测试规范](testing-guidelines.md) 与 [目录结构规范](module-structure.md)。

## 12. 构建命令

始终使用源码目录和构建目录参数：

```powershell
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

这组命令在源码外的 `build/` 目录配置、构建并运行测试。`build/` 已被项目忽略，禁止把其内容提交到仓库。

CMake 3.25 项目可以使用 `CMakePresets.json` 固化常用配置，并在文档中写明所需最低版本。

## 13. 检查清单

- [ ] `cmake_minimum_required()` 与技术栈文档一致。
- [ ] C++17 已显式启用，且关闭编译器扩展。
- [ ] 依赖通过 target 级命令声明。
- [ ] `PUBLIC`、`PRIVATE` 和 `INTERFACE` 使用准确。
- [ ] Qt 模块、自动 MOC/UIC/RCC 和资源文件配置完整。
- [ ] Domain 目标没有 GUI 模块依赖。
- [ ] 第三方依赖版本固定且已登记来源和许可证。
- [ ] 测试通过 `BUILD_TESTING` 和 CTest 接入。
- [ ] 使用 out-of-source 构建，生成目录未提交。

## 参考资料

- [Modern CMake](https://cliutils.gitlab.io/modern-cmake/)
- [CMake 官方文档](https://cmake.org/cmake/help/latest/)
- [Qt 5.15 CMake 手册](https://doc.qt.io/qt-5.15/cmake-manual.html)
- [项目技术栈规范](technology-stack.md)
- [项目架构规范](architecture.md)
