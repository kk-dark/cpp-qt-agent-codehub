# ADR-0006 实现打开文档用例

- 状态：Accepted
- 日期：2026-12-28
- 关联 Issue：#9
- 关联 PR：#43

## 背景

Domain 需要通过文件存储端口读取文本并创建 `Document` 实体。调用方还需要处理空路径、存储读取失败和空文件内容，因此打开行为需要固定输入、输出和状态语义。当前项目使用 C++17，已有 `Result` 只能表达状态和错误，不携带业务值。

## 决策

在 `codehub::domain::use_cases` 命名空间中新增 `OpenDocumentUseCase`。用例通过构造函数接收 `ports::FileStorage` 借用引用，并提供：

```cpp
Result execute(std::string_view path, std::optional<Document>& document) const;
```

执行规则如下：

- 每次执行开始先清空输出 `document`，避免失败时保留上一次成功结果。
- 空路径返回 `ErrorCode::InvalidArgument`，不调用存储端口。
- 通过 `FilePath` 校验路径后调用 `FileStorage::read()`。
- 存储读取失败时直接返回端口提供的错误，输出 `document` 保持为空。
- 读取成功后创建 `Document`，初始 dirty 状态为 `false`。
- 空文本是合法文档内容，读取成功后返回包含空内容的文档。

使用 `std::optional<Document>&` 作为业务值输出，继续复用统一 `Result` 表达错误，避免在 C++17 项目中引入模板 `Result<T>` 或第三方 `expected` 实现。

## 候选方案

### 让用例返回 `std::optional<Document>`

可以直接返回文档或空值，但无法区分空路径、文件不存在和存储读取失败，也无法携带稳定错误描述，因此不采用。

### 扩展为模板 `Result<Document>`

可以把业务值和错误组合在一个返回值中，但会扩大当前公共 API 变化范围，并把模板实例化细节暴露给调用方。现有 `Result` 加输出参数已经满足本 Issue 的需求，因此暂不采用。

### 在打开用例中拒绝空文件

空内容是文本文件的合法状态，拒绝空文件会让 Domain 额外承担不必要的业务约束，并阻碍新建或清空文档的后续流程，因此不采用。

## 影响

- 打开文档的业务规则集中在纯 C++ Domain 用例中。
- 用例只依赖 `FileStorage` 抽象，不依赖本地文件、Qt 或 MCP。
- 调用方必须检查 `Result` 后再读取输出 `std::optional<Document>`。
- 后续修改、保存和关闭用例可以复用相同的端口注入方式和错误协议。

## 验证与迁移

通过 Domain 单元测试覆盖有效路径、空路径、读取失败、空内容和初始 clean 状态。后续文件操作用例继续通过端口注入存储实现，不直接访问文件系统。
