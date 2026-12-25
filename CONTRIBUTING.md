# 贡献指南

## 提交 Issue

提交前先查看是否已有相关讨论。

- 报告缺陷时说明实际现象，并附上版本和复现步骤。
- 提出功能建议时说明遇到的问题和期望的变化。
- 安排工程任务时写明目标和完成标准。
- 疑似安全漏洞请私下联系维护者。
- 涉及重大架构变更、跨模块影响、公共接口或关键技术取舍时，先阅读并更新 [架构决策规范](docs/adr.md)。

## Commit 和 PR 规范

本仓库采用 [Conventional Commits 1.0.0](https://www.conventionalcommits.org/zh-hans/v1.0.0/)。Commit 和 PR 标题均使用以下格式：

原文：

```swift
<type>[optional scope]: <description>

[optional body]

[optional footer(s)]
```

译文：

```text
<类型>[可选 范围]: <描述>

[可选 正文]

[可选 脚注]
```

类型使用小写英文，范围表示受影响的模块，可以省略。描述应说明具体变化，正文用于补充背景和实现细节，脚注用于记录关联议题或破坏性变更。

Commit 格式由 [commitlint 官方 Conventional 配置](https://github.com/conventional-changelog/commitlint/tree/master/%40commitlint/config-conventional)校验。保证提交记录可以直接用于 Conventional Changelog。

提交类型、冒号后的空格、标题非空、标题长度、正文和脚注空行等规则均采用官方预设。新提交必须使用 `type: description` 格式。

| 改动类型 | 示例 |
| --- | --- |
| 新增功能 | `feat(export): 支持按日期导出订单` |
| 修复问题 | `fix(export): 修复导出时遗漏订单的问题` |

更多提交类型、Commit 和 PR 示例见 [Commit 与 PR 案例](docs/commit-and-pr-examples.md)。

破坏兼容性时，在类型后或 scope 后加 `!`，并在提交信息中使用 `BREAKING CHANGE:` 说明迁移办法：

```text
feat(api)!: 将导出接口改为异步任务

BREAKING CHANGE: 导出请求现在返回任务 ID。
```

如果提交用于撤销之前的提交，应以 `revert: ` 开头，后面接被撤销提交的标题。正文应写明 `This reverts commit <hash>.`，其中 `<hash>` 是被撤销提交的 SHA。

## 提交 PR

PR 标题概括整组改动的最终结果，类型按主要目的确定，并由 commitlint 工作流自动检查。一个 PR 解决一个问题。较大功能、公共接口或数据结构变更、新增重要依赖，请先通过 Issue 确认范围。

PR 正文应说明变更动机、最终行为和验证结果。仅引用 Issue 时填写编号，完整解决 Issue 时使用 `Fixes #123`。PR 合并到默认分支后，GitHub 会自动关闭对应 Issue。

PR 正文模板：

```markdown
## 变更简述

## 关联议题
Closes #
```

有合并权限的维护者可以自审并合并自己的 PR，无需另一名维护者批准。自审时请在 PR 中用 `Comment` 记录检查范围、验证结果和结论。GitHub 不允许作者对自己的 PR 提交 `Approve`。

合并前请确认最新提交的必要 CI 检查全部通过，所有评审讨论均已解决。仓库默认且仅使用 **Squash and merge**，以 PR 标题生成最终提交标题。详见[分支规范](docs/branching-guidelines.md#pull-request-与合并)。

## 版本号规范

版本号规则见 [版本控制规范](VERSIONING.md)，变更记录生成和发布流程见 [git-cliff 变更记录](docs/git-cliff.md)。

## 分支规范

禁止直接向 `main` 推送。所有修改都应在符合命名规范的工作分支中完成，通过 Pull Request 并使用 Squash and merge 合并。完整流程见 [分支规范](docs/branching-guidelines.md)。

## 架构决策记录

重大架构变更和会影响后续实现的关键取舍必须在实现前按照 [架构决策规范](docs/adr.md) 在 `docs/adr/` 新建记录。记录应包含背景、选定方案、候选方案、影响和验证方式，并关联对应的 Issue 和 Pull Request。实现过程中出现新的架构级选择时，应先补充记录，再继续当前任务。

## 编码规范

本地检查最近一次 Commit：

```powershell
nvm on
nvm use 22
npm ci
npm run lint:commit
```

如果删除过 `node_modules`，或者首次克隆仓库，必须先运行 `npm ci`。VS Code、命令行和其他 Git 客户端都会调用同一个 `.husky/commit-msg` Hook，不需要在编辑器中单独配置。当前 Hook 使用 `npx --no`，缺少本地依赖时不会联网安装。

`npm ci` 会执行 `prepare` 脚本并安装 Husky。之后每次运行 `git commit` 时，`.husky/commit-msg` 会自动调用 commitlint 检查提交信息。提交信息不符合规则时，提交会被拒绝。

完整的 Commit 和 PR 案例见 [Commit 与 PR 案例](docs/commit-and-pr-examples.md)。

提交 C++ 或 Qt 代码前，按 [C/C++ Linter 说明](docs/cpp-linter.md) 完成本地格式检查和 clang-tidy 检查。

C++ 编码规范见 [C++ 编码规范](docs/cpp-coding-guidelines.md)。

公共 C++ 头文件 API 设计见 [C++ API 设计规范](docs/cpp-api-design-guidelines.md)。

Qt 公共 API 设计见 [Qt API 设计规范](docs/qt-api-design-guidelines.md)。

C++ 注释规范见 [C++ 注释规范](docs/cpp-doxygen-introduction.md)。

生成 API 文档见 [Doxygen 文档生成说明](docs/doxygen.md)。

项目分层、依赖方向和模块边界见 [Qt 项目架构规范](docs/architecture.md)。

语言、Qt、CMake 和第三方库基线见 [技术栈规范](docs/technology-stack.md)。

CMake 构建文件编写见 [CMake 编码规范](docs/cmake-guidelines.md)。

Qt 编码规范见 [Qt 编码规范](docs/qt-coding-guidelines.md)。

Qt 注释规范见 [Qt 注释规范](docs/qt-doxygen-guidelines.md)。
