# C/C++ Linter

本仓库使用 `cpp-linter/cpp-linter-action` 同时运行 clang-format 和 clang-tidy。clang-format 负责排版一致性，clang-tidy 负责静态分析。两者共用 LLVM 23 工具链，项目代码按 C++17 解析。

## 配置文件

| 文件 | 用途 |
| --- | --- |
| `.clang-format` | clang-format 的排版规则，供本地工具、编辑器和 CI 共用。 |
| `.clang-tidy` | clang-tidy 的检查集合，按低、中、高误报风险分类。空的 `tidy-checks` 让 CI 读取此文件。 |
| `.github/workflows/cpp-linter.yml` | GitHub Actions 中的 C/C++ Linter 入口。 |

## clang-format

### 项目排版基线

`.clang-format` 以 LLVM 风格为基线，当前项目约定如下：

| 配置 | 约定 |
| --- | --- |
| `BasedOnStyle: LLVM` | 使用 LLVM 风格作为默认值 |
| `Standard: c++17` | 按 C++17 语法解析 |
| `IndentWidth: 4` | 使用四个空格缩进 |
| `AccessModifierOffset: -4` | `public:`、`private:`、`protected:`、`signals:` 和 `slots:` 相对类体左移四格 |
| `ColumnLimit: 120` | 单行目标宽度为 120 列 |
| `BreakBeforeBraces: Attach` | 左花括号与控制语句或声明保持同行 |
| `PointerAlignment: Right` | 指针星号靠近变量名，例如 `int *value` |
| `DerivePointerAlignment: false` | 不根据已有代码推断指针星号位置 |
| `SortIncludes: Never` | 不自动调整头文件顺序 |
| `AllowShortFunctionsOnASingleLine: Inline` | 仅允许类内联短函数保持单行 |
| `AllowShortIfStatementsOnASingleLine: Never` | `if` 语句体始终换行 |

`.clang-format` 中以 `#` 开头的 `BinPackArguments` 和 `BinPackParameters` 仍是注释，不参与格式化，当前继续使用 LLVM 默认值。

Qt 元对象宏和翻译宏的排版注意事项见 Qt 编码规范。`moc_*.cpp`、`ui_*.h` 和 `qrc_*.cpp` 属于 Qt 自动生成文件，提交前不应手工修改。

### Windows 本地安装

使用 Windows Package Manager 安装 LLVM：

```powershell
winget install LLVM.LLVM
```

如果安装程序没有自动更新系统 `PATH`，以管理员身份打开 PowerShell，执行：

```powershell
$p = [Environment]::GetEnvironmentVariable("Path", "Machine")
if ($p -notlike "*LLVM\bin*") {
    [Environment]::SetEnvironmentVariable(
        "Path",
        "$p;C:\Program Files\LLVM\bin",
        "Machine"
    )
}
```

重新打开 PowerShell 后验证：

```powershell
clang-format --version
clang-tidy --version
```

CI 使用 LLVM 23。若本地版本与 CI 不一致，应安装对应 LLVM 版本，避免本地和 CI 产生不同诊断。

### 本地格式检查

在仓库根目录执行：

```powershell
clang-format --dry-run --Werror --style=file path\to\file.cpp
```

自动修复单个文件：

```powershell
clang-format -i --style=file path\to\file.cpp
```

`--style=file` 会从当前文件所在目录向上查找 `.clang-format`。提交前应对本次修改涉及的 C/C++ 文件逐个执行检查。

## clang-tidy

### 本地使用

`.clang-tidy` 是唯一的规则来源。检查规则前可先验证配置：

```shell
clang-tidy --version
clang-tidy --verify-config
```

真实 CMake 目标应先生成 `compile_commands.json`，再执行：

```shell
clang-tidy -p build path/to/file.cpp
```

编译数据库提供 Qt 头文件路径、预处理宏和实际编译选项。CI 在 `build-ci` 中构建服务和测试，运行 CTest，再使用同一构建目录中的 `compile_commands.json` 执行静态检查。

### 当前规则分级

`.clang-tidy` 当前启用的低风险规则包括核心静态分析、未使用 RAII 对象、`nullptr`、`override`、容器判空、无效的空指针删除判断和可简化布尔表达式。

当前启用的中风险规则包括移动后使用、`using` 类型别名、避免 C 风格转换、`make_unique`、`make_shared`、公共声明中的顶层 `const`、显式构造函数、多态类虚析构、匿名命名空间和头文件定义检查。涉及 Qt 父子对象所有权、隐式共享、生成代码、平台封装或公共 ABI 时，必须人工复核诊断。

高风险规则仍保持关闭，包括完整的 `bugprone-*`、`performance-*`、`portability-*`、所有权模型、枚举布局、命名风格、参数可交换性、异常传播和尾置返回类型检查。新增规则应先在样例代码上验证，再纳入 CI。

每条规则的用途、风险说明和启用状态以根目录 `.clang-tidy` 的中文注释为准。规则清单见 [Clang-Tidy 检查列表](https://clang.llvm.org/extra/clang-tidy/checks/list.html)。

## GitHub Actions

### 触发条件

`.github/workflows/cpp-linter.yml` 在以下情况下运行：

- `pull_request` 的 `opened`、`synchronize` 和 `reopened` 事件；
- `push` 到 `main`、`master` 或 `develop`；
- 变更涉及 C/C++ 源文件、头文件、`CMakeLists.txt`、`.clang-format`、`.clang-tidy` 或本工作流文件。

### 当前 Action 参数

工作流使用 `cpp-linter/cpp-linter-action@v2`，并设置：

| 参数 | 当前值 | 含义 |
| --- | --- | --- |
| `version` | `23` | 使用 LLVM 23 提供的 clang-format 和 clang-tidy |
| `extensions` | `c,h,C,H,cpp,hpp,cc,hh,c++,h++,cxx,hxx` | 参与检查的扩展名 |
| `style` | `file` | 从仓库中的 `.clang-format` 读取排版规则 |
| `tidy-checks` | 空字符串 | 仅使用根目录 `.clang-tidy` 的 `Checks` 配置 |
| `database` | `build-ci` | 使用 CMake 生成的编译数据库 |
| `ignore-format` | 空字符串 | 当前没有额外的 clang-format 排除路径 |
| `ignore-tidy` | 空字符串 | 当前没有额外的 clang-tidy 排除路径 |
| `format-review` | `false` | 不创建 clang-format 的 PR Review |
| `step-summary` | `false` | 不写入 GitHub Actions Job Summary |

工作流声明了 `contents: read` 和 `pull-requests: write` 权限。当前 `thread-comments` 配置被注释，因此不会发布或更新 PR 汇总线程评论。`format-review` 和 `tidy-review` 都未启用，也不会产生行内 Review。

### 失败条件

Action 步骤使用 `id: linter`。最后一步读取 `steps.linter.outputs.checks-failed`，只要 clang-format 或 clang-tidy 报告失败项，作业就以退出码 1 结束。分支保护规则可以把该工作流设置为合并前的必需检查。

当前工作流把 clang-format 和 clang-tidy 配置在同一个 Action 步骤中，文档不把它描述成两个独立的 GitHub Actions 步骤。Action 的具体执行顺序和输出格式以其版本文档为准。

### 权限与评论

如果以后启用 `format-review: true` 或 `tidy-review: true`，需要保留 `pull-requests: write`。如果只希望在同仓库 PR 中更新一个已有线程评论，可使用：

```yaml
thread-comments: ${{ github.event.pull_request.head.repo.full_name == github.repository && 'update' }}
```

来自 fork 的 PR 使用只读令牌时应跳过线程评论。开启 Review 或线程评论后，还应在实际 PR 上验证权限、评论更新和 fork 行为。

## 参考

- [ClangFormat 文档](https://clang.llvm.org/docs/ClangFormat.html)
- [ClangFormatStyleOptions](https://clang.llvm.org/docs/ClangFormatStyleOptions.html)
- [Clang-Tidy 检查列表](https://clang.llvm.org/extra/clang-tidy/checks/list.html)
- [cpp-linter Action 输入和输出](https://cpp-linter.github.io/cpp-linter-action/inputs-outputs/)
- [GitHub Actions 分支保护](https://docs.github.com/en/repositories/configuring-branches-and-merges-in-your-repository/managing-protected-branches/about-protected-branches)
