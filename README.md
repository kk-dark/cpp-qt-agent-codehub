# C++ + Qt + Agent MCP CodeHub

本项目用于构建基于 C++、Qt 和 Agent 的软件操作基础代码架构与代码库。项目通过 MCP（Model Context Protocol）协议连接 Agent 与 Qt 软件，为 Agent 提供统一、可控、可扩展的软件操作入口。

当前阶段以基础架构、协议接入和可复用代码库建设为主。具体软件能力将按照模块逐步实现，并持续遵循仓库现有的文档和工程规范。

## 项目目标

- 建立可扩展的 C++/Qt 应用基础架构和清晰的模块边界。
- 建立 Agent 通过 MCP 调用软件能力的基础链路。
- 支持 MCP 工具、资源和提示等能力的统一接入与管理。
- 完善请求分发、参数校验、结果返回、错误处理、日志和测试基础设施。
- 沉淀可复用的 MCP 适配代码和 Qt 软件操作代码，为后续具体场景提供基础。

## 当前范围

- 使用 C++ 和 Qt 实现软件侧的基础代码架构。
- 按 MCP 和 JSON-RPC 2.0 规范实现 Agent 与软件之间的协议交互。
- 按 UI、ViewModel / Controller、Service / Domain 和 Infrastructure 分层组织代码。
- 使用 CMake 管理构建，使用测试和静态检查保障代码质量。
- 具体业务模块、软件操作能力和 MCP 接口将在后续开发中逐步补齐。

## MCP 文件操作集成测试

使用 CMake 3.25 及以上版本、C++17 编译器和 Qt 5.15 的 Core、Test 模块。在已配置 Qt 5 的开发终端中执行以下命令。

```powershell
cmake -S . -B build-mcp -DBUILD_TESTING=ON -DCMAKE_PREFIX_PATH="$(qmake -query QT_INSTALL_PREFIX)"
cmake --build build-mcp --config Release
ctest --test-dir build-mcp -C Release --output-on-failure --no-tests=error
```

这组命令从当前 Qt 安装中查找依赖，构建服务与测试客户端，再运行跨进程测试。客户端在临时目录中执行打开、修改、保存和关闭，核对落盘内容，并验证参数错误和读写失败时的行为。

手动接入 Agent 时，以 `codehub_mcp` 为 stdio 命令，传入一个专用工作目录作为唯一参数。服务可以修改该目录内已有的 UTF-8 文本文件。工具参数和错误约定见 [MCP 协议](docs/technology-stack.md#mcp-协议)。

## 文档入口

- [贡献指南](CONTRIBUTING.md)
  Issue、Commit、PR 和代码规范的入口说明。
- [版本控制规范](VERSIONING.md)
  版本号、版本发布和变更说明规则。
- [目录结构](docs/module-structure.md)
  仓库目录和文件职责说明。
- [分支规范](docs/branching-guidelines.md)
  分支创建、Pull Request 合并和分支维护规则。
- [架构决策规范](docs/adr.md)
  重大架构变更、关键取舍和技术选型的记录规范。具体记录存放在 `docs/adr/`。

## 开发规范

- [Qt 项目架构规范](docs/architecture.md)
- [架构决策记录](docs/adr.md)
- [技术栈规范](docs/technology-stack.md)
- [C++ 编码规范](docs/cpp-coding-guidelines.md)
- [C++ API 设计规范](docs/cpp-api-design-guidelines.md)
- [Qt 编码规范](docs/qt-coding-guidelines.md)
- [Qt API 设计规范](docs/qt-api-design-guidelines.md)
- [CMake 编码规范](docs/cmake-guidelines.md)
- [测试规范](docs/testing-guidelines.md)
- [C++ 注释规范](docs/cpp-doxygen-introduction.md)
- [Qt 注释规范](docs/qt-doxygen-guidelines.md)
- [Doxygen 详细参考](docs/cpp-doxygen-reference.md)
- [Doxygen 文档生成](docs/doxygen.md)
- [C/C++ Linter 说明](docs/cpp-linter.md)
- [发布说明模板](docs/changelog-template.md)
- [git-cliff 变更记录](docs/git-cliff.md)

Qt 编码规范适用于 Qt 5.15.2 和 Qt 6。Qt 代码同时遵循通用 C++ 编码规范和 Doxygen 注释规范。MCP 相关实现还必须遵循技术栈规范中关于 MCP 和 JSON-RPC 2.0 的约束。

## 协作与提交

- [Commit 与 PR 案例](docs/commit-and-pr-examples.md)

Commit 信息由 commitlint 工作流自动检查。Node.js 环境和本地检查命令见 [贡献指南](CONTRIBUTING.md)。

提交代码前，请先阅读 [贡献指南](CONTRIBUTING.md)，并按照仓库现有规范创建 Issue、Commit 和 PR。
