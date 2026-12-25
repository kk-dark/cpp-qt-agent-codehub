# ADR-0004 定义 Domain 统一结果与错误类型

- 状态：Accepted
- 日期：2026-12-25
- 关联 Issue：#7
- 关联 PR：#41

## 背景

Domain 后续需要实现打开、修改、保存和关闭文档等操作。这些操作必须让调用方区分成功和失败，并提供稳定的错误码与可诊断描述。项目当前使用 C++17，Domain 需要保持纯标准 C++，不能把 Qt、MCP 或 JSON-RPC 类型引入公共接口。

## 决策

在 `codehub::domain` 命名空间中新增统一结果类型：

- `ErrorCode` 使用固定底层类型的强类型枚举，覆盖参数错误、文档状态错误和存储读写错误。
- `Error` 保存 `ErrorCode` 和稳定的 UTF-8 描述文本。`ErrorCode::None` 表示没有错误。
- `Result` 表示不携带业务值的操作结果，提供 `success()`、`failure()`、`is_success()`、`is_failure()` 和 `error()` 接口。

当前结果类型只承担状态和错误传递。后续打开文档等需要同时返回业务对象的操作，可以使用 `Result` 加 `std::optional` 输出参数，或者在新的 Issue 中定义专用带值结果类型。错误描述由 Domain 生成，MCP 层负责把 Domain 错误映射为协议响应。

本 ADR 选择以下最小错误集合：

- `InvalidArgument`
- `DocumentNotFound`
- `DocumentAlreadyOpen`
- `DocumentNotOpen`
- `DocumentDirty`
- `StorageReadFailed`
- `StorageWriteFailed`

## 候选方案

### 使用异常作为跨模块结果协议

异常可以减少显式返回值，但会让调用方依赖异常类型和捕获路径，难以统一映射为 MCP 错误响应，也不符合公共 API 默认使用明确错误结果的规范，因此不采用。

### 使用 `std::expected`

`std::expected` 在 C++23 才成为标准库设施，当前项目基线是 C++17。引入第三方实现会增加依赖和 ABI 评估范围，因此不采用。

### 使用模板 `Result<T>`

模板可以把业务值和错误组合在同一类型中，但会把实现细节暴露给所有调用方，并扩大当前 Issue 的接口范围。当前先提供状态结果，带值操作在实际需求明确后单独设计。

## 影响

- Domain 操作拥有统一的成功、失败、错误码和描述语义。
- Domain 公共接口不依赖 Qt、MCP、JSON-RPC 或文件系统 API。
- 后续 Infrastructure 错误需要转换为 `StorageReadFailed` 或 `StorageWriteFailed`。
- MCP 层可以把多个 Domain 存储错误映射为现有协议约定的 `storage_error` 文本码。
- 新增错误码后不得复用既有枚举值或改变其含义。

## 验证与迁移

通过 Domain 单元测试覆盖成功结果、失败结果、错误码和错误描述。后续文件操作端口和用例必须使用这些类型表达可观察失败，并在对应 Issue 中补充错误映射测试。
