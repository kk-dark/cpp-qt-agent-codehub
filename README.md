# Hub-Template

本仓库用于维护项目协作规范、版本控制规则和 C++/Qt 开发文档，为贡献者和自动化代理提供统一的工作约定。

## 文档入口

- [贡献指南](CONTRIBUTING.md)
  Issue、Commit、PR 和代码规范的入口说明。
- [版本控制规范](VERSIONING.md)
  版本号、版本发布和变更说明规则。
- [目录结构](docs/module-structure.md)
  仓库目录和文件职责说明。

## 开发规范

- [C++ 编码规范](docs/cpp-coding-guidelines.md)
- [C++ API 设计规范](docs/cpp-api-design-guidelines.md)
- [Qt API 设计规范](docs/qt-api-design-guidelines.md)
- [Qt 项目架构规范](docs/architecture.md)
- [技术栈规范](docs/technology-stack.md)
- [CMake 编码规范](docs/cmake-guidelines.md)
- [C++ 注释规范](docs/cpp-doxygen-introduction.md)
- [Doxygen 详细参考](docs/cpp-doxygen-reference.md)
- [Doxygen 文档生成](docs/doxygen.md)
- [Qt 编码规范](docs/qt-coding-guidelines.md)
- [Qt 注释规范](docs/qt-doxygen-guidelines.md)
- [发布说明模板](docs/changelog-template.md)
- [git-cliff 变更记录](docs/git-cliff.md)

Qt 编码规范适用于 Qt 5.15.2 和 Qt 6。Qt 代码同时遵循通用 C++ 编码规范和 Doxygen 注释规范。

## 协作案例

- [Commit 与 PR 案例](docs/commit-and-pr-examples.md)

Commit 信息由 commitlint 工作流自动检查。Node.js 环境和本地检查命令见 [贡献指南](CONTRIBUTING.md)。

提交代码前，请先阅读 [贡献指南](CONTRIBUTING.md)，并按照仓库现有规范创建 Issue、Commit 和 PR。
