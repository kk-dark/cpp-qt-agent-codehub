#pragma once

#include "domain/document.hpp"
#include "domain/ports/file_storage.hpp"
#include "domain/result.hpp"

#include <optional>
#include <string_view>

namespace codehub::domain::use_cases {

/// @brief 通过文件存储端口读取文本并创建文档实体的 Domain 用例。
class OpenDocumentUseCase final {
public:
    /// @brief 使用文件存储端口创建打开文档用例。
    /// @param storage 提供读取能力的借用端口，生命周期由调用方负责。
    explicit OpenDocumentUseCase(ports::FileStorage &storage) noexcept;

    /// @brief 打开指定路径的文档。
    /// @param path 待读取的非空文件路径。
    /// @param document 用于接收打开文档的输出值，失败时保持为空。
    /// @return 成功返回 Result::success()，失败返回参数或存储错误。
    /// @remarks 空文本是合法文档内容，成功打开后文档初始为 clean。
    [[nodiscard]] Result execute(std::string_view path, std::optional<Document> &document) const;

private:
    ports::FileStorage &storage_;
};

} // namespace codehub::domain::use_cases
