# git-cliff 变更记录

本项目使用 [git-cliff](https://git-cliff.org/) 根据 Conventional Commits 自动生成变更记录和 GitHub Release 发布说明。配置文件位于仓库根目录的 [`cliff.toml`](../cliff.toml)。

## Commit 分组

配置与 [commitlint 官方 Conventional 配置](https://github.com/conventional-changelog/commitlint/tree/master/%40commitlint/config-conventional)保持一致：

| Commit 类型 | 变更记录分组 |
| --- | --- |
| `feat` | 功能 |
| `fix` | 修复 |
| `perf` | 性能 |
| `refactor` | 重构 |
| `docs` | 文档 |
| `test` | 测试 |
| `build` | 构建 |
| `ci` | 持续集成 |
| `chore`、`style` | 维护 |
| `revert` | 撤销 |

历史上不符合 Conventional Commits 的提交仍会保留，并归入“其他”。新提交必须遵循 [贡献指南](../CONTRIBUTING.md) 中的格式。更多示例见 [Commit 与 PR 案例](commit-and-pr-examples.md)。

## 本地使用

Windows 使用以下命令安装：

```powershell
winget install git-cliff
git-cliff --version
```

其他平台安装与当前平台匹配的 git-cliff 后，在仓库根目录执行：

```powershell
# 生成完整 CHANGELOG.md
git-cliff --output CHANGELOG.md

# 只查看未发布提交
git-cliff --unreleased

# 生成当前标签对应的发布说明
git-cliff --latest --strip header
```

配置文件会按 `vMAJOR.MINOR.PATCH` 和预发布标签查找版本边界。正式版本标签应遵循 [版本控制规范](../VERSIONING.md)。

## GitHub Actions

[`.github/workflows/changelog.yml`](../.github/workflows/changelog.yml) 在推送 `v*` 标签时执行：

1. 检出完整提交历史和已有标签。
2. 使用 `cliff.toml` 生成当前版本发布说明。
3. 创建或更新对应的 GitHub Release。

工作流使用 `contents: write` 创建 Release，仓库设置必须允许 Actions 创建和更新 Release。

## 发布流程

```powershell
git switch main
git pull --ff-only origin main
git tag -a v1.1.0 -m "chore(release): 发布 v1.1.0"
git push origin v1.1.0
```

推送标签后，GitHub Actions 会生成 Release 说明。版本号递增规则见 [版本控制规范](../VERSIONING.md)，发布说明的人工补充格式见 [发布说明模板](changelog-template.md)。
