#pragma once

#include <cstdint>
#include <memory>
#include <string>

namespace codehub::domain {

/// @brief Domain 操作的稳定错误码。
enum class ErrorCode : std::uint32_t {
    /// @brief 没有错误。
    None = 0,
    /// @brief 输入参数不满足操作约束。
    InvalidArgument,
    /// @brief 请求的文档不存在。
    DocumentNotFound,
    /// @brief 请求打开的文档已经处于打开状态。
    DocumentAlreadyOpen,
    /// @brief 请求需要已打开的文档。
    DocumentNotOpen,
    /// @brief 文档存在未保存的修改。
    DocumentDirty,
    /// @brief 从存储读取文档失败。
    StorageReadFailed,
    /// @brief 向存储写入文档失败。
    StorageWriteFailed,
};

/// @brief 携带错误码和稳定描述的 Domain 错误值。
struct Error {
    /// @brief 错误码，ErrorCode::None 表示没有错误。
    ErrorCode code{ErrorCode::None};
    /// @brief 面向日志和上层适配器的稳定错误描述。
    std::string message;
};

/// @brief 表示不携带业务值的 Domain 操作结果。
///
/// Result 只管理成功或失败状态。需要返回业务对象的操作应在后续接口中明确
/// 业务值的承载方式，并继续使用 Error 表达失败原因。
class Result final {
public:
    /// @brief 创建成功结果。
    /// @return 错误码为 ErrorCode::None 的结果。
    [[nodiscard]] static Result success();

    /// @brief 创建失败结果。
    /// @param error 失败原因和稳定描述。
    /// @return 携带指定错误的结果。
    [[nodiscard]] static Result failure(Error error);

    /// @brief 销毁结果对象。
    ~Result();

    Result(const Result &other);
    Result &operator=(const Result &other);
    Result(Result &&other) noexcept;
    Result &operator=(Result &&other) noexcept;

    /// @brief 判断操作是否成功。
    /// @return 错误码为 ErrorCode::None 时返回 true。
    [[nodiscard]] bool is_success() const noexcept;

    /// @brief 判断操作是否失败。
    /// @return 错误码不为 ErrorCode::None 时返回 true。
    [[nodiscard]] bool is_failure() const noexcept;

    /// @brief 返回结果携带的错误。
    /// @return 错误值的只读引用。成功结果的错误码为 ErrorCode::None。
    [[nodiscard]] const Error &error() const noexcept;

private:
    explicit Result(Error error);

    class Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace codehub::domain
