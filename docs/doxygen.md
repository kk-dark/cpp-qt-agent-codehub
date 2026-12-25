# Doxygen 文档生成

本项目使用 Doxygen `1.18.0` 从 `src/` 生成公共 C++/Qt API 文档。配置文件位于仓库根目录的 [`Doxyfile`](../Doxyfile)，测试代码、第三方代码和 Qt 自动生成文件不进入 API 文档。

## 安装

Windows 使用项目约定的工具安装命令：

```powershell
winget install Doxygen.Doxygen
winget install Graphviz.Graphviz
doxygen -v
dot -V
```

`doxygen -v` 应输出 `1.18.0`。Graphviz 的 `dot` 用于生成类图和依赖图。没有安装 Graphviz 时，可以生成普通 HTML 文档，但图表不会生成。

## 生成文档

在仓库根目录执行：

```powershell
doxygen Doxyfile
```

生成结果位于 `docs/api/html/`，入口文件为 `docs/api/html/index.html`。警告写入 `docs/api/warnings.log`。

`Doxyfile` 使用以下范围：

- `src/` 及其子目录中的 C、C++ 和 QML 文件。
- 头文件和源文件中的公共实体。
- Qt 元对象宏按声明语义解析，不展开为实现细节。
- `test/`、`third_party/`、`thirdparty/` 和 `build/` 目录。
- `moc_*.cpp`、`moc_*.h`、`ui_*.h`、`qrc_*.cpp` 等自动生成文件。

## 编写要求

- 公共 API 在头文件中添加 Doxygen 注释，遵循 [C++ 注释规范](cpp-doxygen-introduction.md)。
- Qt 的属性、信号、槽、模型角色和 QML 可见接口遵循 [Qt 注释规范](qt-doxygen-guidelines.md)。
- `@param`、`@return`、`@throws` 等参数必须与实际声明一致。
- 私有实现默认不生成文档。需要公开说明的接口必须放在公共头文件中。
- 生成目录只用于本地或 CI 构建，不应提交生成的 HTML、XML 和警告文件。

完整关键字和高级用法见 [Doxygen 详细参考](cpp-doxygen-reference.md)。

## CI 使用建议

CI 可以使用与本地相同的 Doxygen 版本执行：

```powershell
doxygen Doxyfile
```

检查 `docs/api/warnings.log`。新增公共 API 时，应修复文档错误和未记录公共实体的警告。当前配置将 `WARN_AS_ERROR` 保持为 `NO`，项目可以在稳定后将其改为 `YES`，再把文档警告作为必需检查。

## GitHub Pages

`.github/workflows/doxygen.yml` 会在以下事件构建文档。推送和 Pull Request 仅在匹配路径发生变化时触发：

- 推送到 `main`，且修改了 `src/**`、`Doxyfile`、Doxygen 说明文档或该工作流。
- 针对 `main` 的 Pull Request，且修改了上述路径。
- 从 `main` 手动运行工作流。

Pull Request 只构建并检查文档，不上传 Pages 构建产物。仓库启用 Pages 后，推送到 `main` 或从 `main` 手动运行工作流时，构建产物会发布到 GitHub Pages。

首次启用时，在仓库设置中将 **Pages → Build and deployment → Source** 设置为 **GitHub Actions**。工作流使用 `github-pages` 环境，并需要 `pages: write` 和 `id-token: write` 权限。相关配置遵循 [GitHub Pages 自定义工作流说明](https://docs.github.com/en/pages/getting-started-with-github-pages/using-custom-workflows-with-github-pages)。

工作流使用 Doxygen 官方 GitHub Release 中的 Linux 二进制包，并校验固定的 SHA-256 摘要。Pages 发布使用 GitHub 官方的 [configure-pages](https://github.com/actions/configure-pages)、[upload-pages-artifact](https://github.com/actions/upload-pages-artifact) 和 [deploy-pages](https://github.com/actions/deploy-pages) Actions。
