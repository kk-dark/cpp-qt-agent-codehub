# Agent 工作规则

## Issue 驱动开发与 gh CLI 自动工作流

所有代码、文档、配置和构建修改都必须先有对应的 GitHub Issue。没有现成 Issue 时，先使用仓库 Issue 模板创建一个最小、可验收的任务，再创建工作分支和修改文件。

每个 Issue、工作分支和 Pull Request 只处理一个相互关联的目标。开始编码前先从最新的 `main` 创建分支，确认分支名称和 Issue 目标一致。实现过程中只修改当前 Issue 的范围，不把顺手优化、重构或其他需求混入当前分支。

## 架构决策记录

当任务涉及重大架构变更、影响多个模块或后续维护的决策、公共接口或协议兼容性、依赖方向、数据格式、技术选型，以及存在两个可行方案的关键取舍时，必须在修改前按照 [架构决策规范](docs/adr.md) 在 `docs/adr/` 创建或更新 ADR。记录应与对应 Issue 和 PR 互相引用。

执行这类任务时，先在 `docs/adr/` 按规范新建 `Proposed` 状态的记录，再实现代码或文档。记录至少说明背景、待解决问题、选定方案、候选方案、影响、验证方式和回滚或迁移要求。评审通过后将状态更新为 `Accepted`。未采用的方案记录为 `Rejected`，被新决策取代的记录标记为 `Superseded`，并链接替代记录。

局部命名、单个函数实现、格式调整和不改变模块边界的常规修复不需要新增 ADR。若实现过程中出现新的架构级选择，暂停当前选择的顺手实现，先补充 ADR，再继续当前 Issue。

如果完成当前目标时发现了范围外的新问题或 Bug：

1. 停止对该问题的顺手修改，保留当前 Issue 的边界。
2. 记录复现条件、影响范围和相关文件。
3. 先提交新的 Bug Issue，使用 `[Bug]` 标题和仓库 Bug 模板。
4. 不在当前分支修复该 Bug。Bug 修复应从最新 `main` 创建独立分支，使用独立提交和 Pull Request。
5. 如果新问题阻塞当前 Issue，说明阻塞关系并拆分任务，不通过临时改动绕过边界。

完成当前 Issue 后，优先使用 `gh` CLI 自动完成 Pull Request 生命周期。以下命令组按顺序执行。

```powershell
# 确认 GitHub CLI 已登录，并确认当前分支和远程状态可用于创建 Pull Request。
gh auth status
git status --short --branch
git push -u origin <工作分支>

# 使用仓库 PR 模板创建 Pull Request，正文文件应包含变更简述、验证结果和 Issue 关联关系。
gh pr create --repo kk-dark/cpp-qt-agent-codehub `
    --base main `
    --head <工作分支> `
    --title "<符合 Conventional Commits 的 PR 标题>" `
    --body-file <PR 正文文件>

# 持续等待必要 CI 检查完成，避免在检查仍运行或失败时进入合并步骤。
gh pr checks <PR 编号> --repo kk-dark/cpp-qt-agent-codehub --watch

# 以 Comment 记录自审范围、验证结果和合并结论。作者不得提交 Approve。
gh pr review <PR 编号> `
    --repo kk-dark/cpp-qt-agent-codehub `
    --comment `
    --body-file <自审正文文件>

# 通过仓库默认的 Squash and merge 合并，并在合并成功后删除远程工作分支。
gh pr merge <PR 编号> `
    --repo kk-dark/cpp-qt-agent-codehub `
    --squash `
    --auto `
    --delete-branch
```

命令执行后必须核对 PR 已合并、合并提交已生成、Issue 状态符合预期，并同步本地 `main`。如果身份验证、CI、分支保护或合并队列导致命令失败，保留本地提交和远程分支，记录具体失败原因，不使用强制推送或绕过保护的方式继续。

## 修改后的版本控制流程

每次完成一组逻辑完整的文件修改后，必须按以下顺序处理：

1. 检查变更范围，确认没有把无关文件或生成文件加入提交。
2. 运行与本次修改相关的检查，并确认 `git diff --check` 通过。
3. 根据仓库的 Conventional Commits 规范编写提交信息，格式为：

   ```text
   <type>[optional scope]: <description>
   ```

   提交描述使用中文，准确概括本次修改。破坏性变更必须使用 `!`，并在提交正文或脚注中说明 `BREAKING CHANGE:` 和迁移办法。
4. 创建 Git 提交。一个提交只包含一个逻辑变更，禁止使用无意义的提交信息。
5. 将提交推送到当前工作分支对应的 GitHub 远程分支。
6. 推送后检查远程分支状态，确认提交已经同步。

## 推送约束

- 遵循[分支规范](docs/branching-guidelines.md)，所有变更通过 Pull Request 合并，禁止直接向 `main` 推送。
- 有合并权限的维护者可以自审自己的 PR。自审时用 `Comment` 记录检查范围、验证结果和结论。合并前确认最新提交的必要 CI 检查全部通过且评审讨论均已解决。
- 仓库默认且仅使用 **Squash and merge**。合并前核对 PR 标题和最终提交信息，确保符合 Conventional Commits 规范。
- 禁止强制推送、删除远程分支或改写他人已经共享的提交历史。
- 如果提交检查、身份验证、分支保护或网络问题导致提交或推送失败，保留本地提交并明确报告失败原因和下一步需要处理的事项。
- 如果用户明确要求只修改文件、暂不提交或暂不推送，以用户当前指令为准。
