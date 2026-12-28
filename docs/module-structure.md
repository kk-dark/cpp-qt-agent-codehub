# 目录结构

本文说明仓库当前的目录和文件职责。新增文件时，应放入与其用途对应的目录，并同步更新本文的目录树和说明。

运行时代码放在 `src/`，测试代码放在与 `src/` 同级的 `test/`。当前包含 MCP 文本文件服务与跨进程集成测试。

下方目录树包含后续开发预留的目录，实际不存在的目录应在对应功能开始开发时创建。

## 目录树

```text
.
├── .clang-format
├── .clang-tidy
├── CMakeLists.txt
├── Doxyfile
├── cliff.toml
├── .nvmrc
├── .husky/
│   ├── .gitignore
│   └── commit-msg
├── commitlint.config.mjs
├── package.json
├── package-lock.json
├── .github/
│   ├── ISSUE_TEMPLATE/
│   │   ├── Bug提交.md
│   │   ├── 功能建议.md
│   │   ├── 维护任务.md
│   │   └── 文档更新.md
│   ├── workflows/
│   │   ├── commitlint.yml
│   │   ├── cpp-linter.yml
│   │   ├── changelog.yml
│   │   └── doxygen.yml
│   └── pull_request_template.md
├── docs/
│   ├── adr.md
│   ├── adr/
│   │   ├── 0001-separate-adr-records.md
│   │   └── 0002-file-path-value-object.md
│   ├── architecture.md
│   ├── branching-guidelines.md
│   ├── changelog-template.md
│   ├── cmake-guidelines.md
│   ├── cpp-linter.md
│   ├── commit-and-pr-examples.md
│   ├── cpp-api-design-guidelines.md
│   ├── cpp-coding-guidelines.md
│   ├── cpp-doxygen-introduction.md
│   ├── cpp-doxygen-reference.md
│   ├── doxygen.md
│   ├── git-cliff.md
│   ├── module-structure.md
│   ├── qt-api-design-guidelines.md
│   ├── qt-doxygen-guidelines.md
│   ├── qt-coding-guidelines.md
│   ├── testing-guidelines.md
│   └── technology-stack.md
├── CONTRIBUTING.md
├── src/
│   ├── app/
│   │   └── main.cpp
│   ├── ui/
│   ├── presentation/
│   │   ├── mcp_server.hpp
│   │   └── mcp_server.cpp
│   ├── domain/
│   │   ├── domain.cpp
│   │   ├── document.hpp
│   │   ├── document.cpp
│   │   ├── file_path.hpp
│   │   ├── file_path.cpp
│   │   ├── result.hpp
│   │   ├── result.cpp
│   │   ├── ports/
│   │   │   └── file_storage.hpp
│   │   └── use_cases/
│   │       ├── open_document.hpp
│   │       └── open_document.cpp
│   └── infrastructure/
│       ├── local_store.hpp
│       └── local_store.cpp
├── test/
│   ├── unit/
│   │   └── domain_test.cpp
│   ├── component/
│   └── integration/
│       └── mcp_file_test.cpp
├── README.md
└── VERSIONING.md
```

## 根目录文件

| 文件 | 用途 |
| --- | --- |
| `.clang-format` | C++ 和 Qt 代码的统一排版配置，供本地工具、编辑器和 CI 共用。 |
| `CMakeLists.txt` | 构建纯 C++ 的 `domain`、`codehub_mcp` 服务和可选的 Qt Test 客户端。 |
| [.clang-tidy](../.clang-tidy) | C++17 和 Qt 业务代码的静态分析基线，每项附有适用范围。 |
| `Doxyfile` | Doxygen 公共 C++/Qt API 文档生成配置。 |
| `cliff.toml` | git-cliff 的提交分组和变更记录模板配置。 |
| `.nvmrc` | 本地和 CI 共用的 Node.js 主版本。 |
| `.husky/commit-msg` | Git `commit-msg` 钩子，在提交创建前调用 commitlint。 |
| `commitlint.config.mjs` | 继承 commitlint 官方 Conventional Commits 规则。 |
| `package.json`、`package-lock.json` | 锁定 commitlint 工具依赖和本地检查命令。 |
| `README.md` | 项目简介、使用说明和快速入口。 |
| `CONTRIBUTING.md` | Issue、Commit、PR 和编码规范的入口说明。 |
| `AGENTS.md` | Agent 执行 Issue、分支、提交、PR 和架构决策记录工作流时必须遵循的规则。 |
| `VERSIONING.md` | 版本号和发布版本的管理规则。 |

## `.github/`

`.github/` 保存 GitHub 仓库协作配置。

| 路径 | 用途 |
| --- | --- |
| `.github/pull_request_template.md` | 创建 PR 时使用的默认正文模板。 |
| `.github/ISSUE_TEMPLATE/` | Issue 模板，按缺陷、功能建议、维护任务和文档更新分类。 |
| `.github/workflows/` | GitHub Actions 工作流，包括 C/C++ Linter、Commit/PR 标题检查、git-cliff 发布说明和 Doxygen Pages 发布。 |

Issue 模板只负责收集问题信息，具体提交和 PR 规则见 [贡献指南](../CONTRIBUTING.md)。

## `docs/`

`docs/` 保存需要独立阅读或持续维护的规范和参考资料。

| 文件 | 用途 |
| --- | --- |
| `adr.md` | ADR 文件命名、状态流转、模板和提交规范。 |
| `adr/` | 按独立文件保存重大架构变更、关键取舍和技术选型的决策记录。 |
| `architecture.md` | Qt 项目的分层、依赖方向、模块边界和测试约束。 |
| `branching-guidelines.md` | 分支创建、命名、Pull Request 合并和分支删除规则。 |
| `changelog-template.md` | 版本发布说明和附件列表的模板。 |
| `cmake-guidelines.md` | 基于 Modern CMake 的 CMake 目标、依赖、Qt 构建和测试规范。 |
| `commit-and-pr-examples.md` | Commit 类型、Commit 标题和 PR 正文的完整案例。 |
| `cpp-api-design-guidelines.md` | 通用 C++ 公共头文件 API 的设计、ABI 和兼容性规范。 |
| `cpp-coding-guidelines.md` | 通用 C++ 编码规范。 |
| `cpp-doxygen-introduction.md` | 面向日常使用的精简 Doxygen 注释规范。 |
| `cpp-doxygen-reference.md` | Doxygen 关键字和高级用法的详细参考。 |
| `doxygen.md` | Doxygen 安装、生成命令、输入范围和文档检查说明。 |
| `git-cliff.md` | git-cliff 配置、提交分组、本地生成和 GitHub Release 流程。 |
| `qt-doxygen-guidelines.md` | Qt 信号、槽、属性、模型和界面相关的注释规范。 |
| `qt-api-design-guidelines.md` | Qt 公共 API 对 QObject、元对象、线程和 Qt 类型的补充规范。 |
| `qt-coding-guidelines.md` | Qt 5.15.2 和 Qt 6 的专属编码规范。 |
| `testing-guidelines.md` | 测试目录、命名、分层、Qt 测试和 CTest 接入规范。 |
| `technology-stack.md` | C++、Qt、CMake、第三方库和工具版本基线。 |
| `module-structure.md` | 仓库目录结构和文件职责说明。 |
| `cpp-linter.md` | C/C++ Linter 说明，包含 clang-format 排版、clang-tidy 静态分析、本地检查方法和 CI 配置。 |

## `src/` 和 `test/`

`src/` 保存产品运行时代码，按架构层组织。推荐的层次和职责见 [Qt 项目架构规范](architecture.md)。

`app/main.cpp` 组装服务并处理标准输入输出。`presentation/mcp_server` 解析 JSON-RPC 和分发 MCP 请求。`domain/document` 保存文件路径、文本内容和 dirty 状态，不执行文件系统访问。`domain/result` 提供 Domain 统一错误码、错误描述和无业务值操作结果。`domain/ports/file_storage` 定义文本存储端口，不包含具体文件系统实现。`domain/use_cases/open_document` 通过存储端口读取文本并创建干净的文档实体。`infrastructure/local_store` 负责读写工作目录下的 UTF-8 文本文件。

`test/integration/mcp_file_test.cpp` 以独立客户端启动服务，通过 MCP 调用四个文件工具，用临时目录中的真实文件验证结果。

`test/unit/domain_test.cpp` 作为 Domain 单元测试 smoke test，不启动 Qt 应用，不访问数据库、网络或真实文件系统。

`test/` 与 `src/` 同级，保存正式测试代码，不属于运行时模块。测试目录应按测试类型和被测源码模块组织：

| 目录 | 用途 |
| --- | --- |
| `test/unit/` | 测试单个实体、函数或服务。 |
| `test/component/` | 测试多个模块协作时的行为。 |
| `test/integration/` | 测试外部依赖、完整流程或真实组件集成。 |

规范之间的关系如下：

```text
CONTRIBUTING.md
├── 提交和 PR 规则
├── VERSIONING.md
├── docs/cpp-api-design-guidelines.md
│   └── 通用公共 C++ API 规则
├── docs/cpp-coding-guidelines.md
│   ├── docs/cpp-doxygen-introduction.md
│   └── docs/cpp-doxygen-reference.md
└── docs/qt-api-design-guidelines.md
    ├── 复用 C++ API 设计规范
    ├── 复用 Qt 编码规范
    └── 复用 Qt 注释规范
```

## 新增文件的放置规则

- 新增协作配置放入 `.github/` 下对应目录。
- 新增规范、参考资料和较长的使用说明放入 `docs/`。
- 根目录只保留项目入口文档和仓库级管理文件。
- 运行时代码放入 `src/`，正式测试代码放入与其同级的 `test/`。
- 新增目录或文件后，必须更新本文的目录树和文件说明。
