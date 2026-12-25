#pragma once

#include "domain/file_path.hpp"

#include <memory>
#include <string>

namespace codehub::domain {

/// @brief 保存文件路径、文本内容和未保存修改状态的文档实体。
///
/// Document 只管理内存中的 Domain 状态，不执行文件系统访问，也不依赖 Qt。
class Document final {
public:
    /// @brief 使用文件路径和初始内容创建文档。
    /// @param path 文档对应的非空文件路径。
    /// @param content 文档初始文本内容。
    /// @remarks 新建文档的 dirty 状态为 false。
    Document(FilePath path, std::string content);

    /// @brief 销毁文档实体。
    ~Document();

    Document(const Document &other);
    Document &operator=(const Document &other);
    Document(Document &&other) noexcept;
    Document &operator=(Document &&other) noexcept;

    /// @brief 返回文档路径。
    /// @return 文档路径的只读引用。
    [[nodiscard]] const FilePath &path() const noexcept;

    /// @brief 返回当前文本内容。
    /// @return 文本内容的只读引用。
    [[nodiscard]] const std::string &content() const noexcept;

    /// @brief 返回文档是否包含未保存的内容修改。
    /// @return 已修改且尚未由外部流程确认保存时返回 true。
    [[nodiscard]] bool is_dirty() const noexcept;

    /// @brief 更新文档文本内容。
    /// @param content 新的文本内容。
    /// @remarks 只有内容实际变化时才将 dirty 状态设置为 true。
    void set_content(std::string content);

private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace codehub::domain
