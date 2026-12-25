# 分支规范

本文规定分支的创建、命名、合并和删除方式。所有修改都应在工作分支中完成，并通过 Pull Request 合并到 `main`。

## 默认分支

- `main` 是受保护的默认分支。
- 禁止直接向 `main` 推送提交。
- 禁止在 `main` 上直接修改、提交或强制推送。
- 需要修改仓库内容时，先从最新的 `main` 创建工作分支。

## 开发流程

1. 从最新的 `main` 创建工作分支。
2. 在工作分支中完成代码、文档或配置修改。
3. 使用符合 [Commitlint 规范](../CONTRIBUTING.md#commit-和-pr-规范)的提交信息。
4. 在本地完成适用的格式检查、静态分析和测试。
5. 推送工作分支并创建 Pull Request，目标分支为 `main`。
6. 完成自审或由其他维护者评审。根据评审意见修改后，推送到同一工作分支并重新验证。
7. 确认评审通过、讨论已解决且最新提交的必要 CI 检查全部通过后，使用 Squash and merge 合并。
8. 合并完成后删除远程工作分支和本地对应分支。

一个分支只处理一个相互关联的问题。发现范围明显扩大时，应拆分为多个 Issue、分支和 Pull Request。

## 分支命名

分支名使用以下格式：

```text
<type>/<short-description>
```

`<type>` 使用与 Commitlint 一致的小写类型，`<short-description>` 使用简短、明确、便于搜索的英文短语，并使用连字符分隔单词。

| 用途 | 前缀 | 示例 |
| --- | --- | --- |
| 新增功能 | `feat/` | `feat/export-by-date` |
| 修复问题 | `fix/` | `fix/export-last-order` |
| 更新文档 | `docs/` | `docs/branching-guidelines` |
| 构建系统 | `build/` | `build/update-cmake` |
| 工程维护 | `chore/` | `chore/update-dependencies` |
| 持续集成 | `ci/` | `ci/check-pr-title` |
| 代码重构 | `refactor/` | `refactor/date-parser` |
| 性能优化 | `perf/` | `perf/batch-order-query` |
| 代码样式 | `style/` | `style/format-cpp` |
| 测试修改 | `test/` | `test/export-date-range` |
| 撤销修改 | `revert/` | `revert/remove-date-filter` |

分支前缀应与该分支最终提交的主要目的保持一致。不使用与 [Commitlint 规范](../CONTRIBUTING.md#commit-和-pr-规范) 类型不一致的前缀。

分支名还应遵守以下规则：

- 只使用小写英文、数字和连字符。
- 不使用空格、中文、下划线和连续斜杠。
- 不使用个人姓名、机器名或临时编号作为唯一标识。
- 不使用 `main`、`master`、`develop` 等受保护分支名称。
- 分支名应简短，并能表达改动目标。

## Pull Request 与合并

- Pull Request 的目标分支固定为 `main`。
- Pull Request 标题遵循 Commitlint 规范，并概括合并后整组改动的主要结果。
- Pull Request 正文使用仓库模板，说明变更简述，并在完整解决议题时使用 `Fixes #123`。
- 有合并权限的维护者可以自审自己的 Pull Request，无需另一名维护者批准。其他贡献者的 Pull Request 由维护者评审后合并。
- 自审时，使用 `Comment` 记录检查范围、验证结果和评审结论。GitHub 不允许作者对自己的 Pull Request 提交 `Approve`。
- 合并前，确认最新提交的必要 CI 检查全部通过、验证已完成且所有评审讨论已解决。追加提交后，重新评审变更并等待 CI 通过。
- 仓库默认且仅启用 **Squash and merge**，每个 Pull Request 在 `main` 上生成一个提交。
- 最终提交标题默认取自 Pull Request 标题。合并前确认标题符合 Commitlint 规范，破坏性变更须保留 `!` 和说明迁移办法的 `BREAKING CHANGE:` 脚注。

## 同步主分支

Pull Request 生命周期较长时，应及时将 `main` 的最新变更同步到工作分支，并重新运行本地检查。同步方式遵循项目维护者要求，禁止使用强制推送覆盖他人提交。

## 分支删除

- Pull Request 合并后，应删除远程工作分支。
- 远程分支删除后，应删除本地对应分支。
- 未合并分支只有在确认不再需要时才删除。
- 删除前应确认分支上的改动已经合并、迁移或明确放弃。
- 不删除 `main` 和其他受保护分支。

常用命令如下：

```powershell
# 创建工作分支
git switch main
git pull --ff-only origin main
git switch -c docs/branching-guidelines

# 推送工作分支并设置上游
git push -u origin docs/branching-guidelines

# 删除已合并的本地分支
git switch main
git branch -d docs/branching-guidelines

# 删除已合并的远程分支
git push origin --delete docs/branching-guidelines
```

## 最小检查清单

- [ ] 修改不在 `main` 分支直接完成。
- [ ] 分支从最新的 `main` 创建。
- [ ] 分支前缀与改动类型一致。
- [ ] Commit 和 PR 标题符合 Commitlint 规范。
- [ ] 已完成适用的本地检查和测试。
- [ ] 已记录自审结论或通过维护者评审，所有评审讨论已解决。
- [ ] 最新提交的必要 CI 检查全部通过。
- [ ] 已核对最终提交标题和必要脚注，使用 Squash and merge 合并。
- [ ] 合并后已删除工作分支。
