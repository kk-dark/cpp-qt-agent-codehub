#pragma once

#include <optional>
#include <string>

namespace codehub {

/// @brief 单线程文本存储端口。路径和内容均使用 UTF-8。
class TextStore {
public:
    virtual ~TextStore() = default;
    /// @brief 读取已有文档，失败时返回空 optional，空文本仍为成功。
    virtual std::optional<std::string> read(const std::string &path) = 0;
    /// @brief 替换已有文档的内容，写入失败时返回 false。
    virtual bool write(const std::string &path, const std::string &content) = 0;
};

/// @brief 文件操作的稳定结果，存储失败与会话状态错误分开处理。
enum class FileResult { Success, NotOpen, AlreadyOpen, Unsaved, StorageError };

/// @brief 单线程单文档会话。调用者须保证存储端口的生命周期覆盖会话。
class DocumentSession {
public:
    /// @brief 借用存储端口，不转移所有权。
    explicit DocumentSession(TextStore &store) : store_(store) {}
    /// @brief 打开非空路径。已有文档或读取失败时保留当前状态。
    FileResult open(const std::string &path);
    /// @brief 替换指定文档的内存文本，路径不匹配时返回 NotOpen。
    FileResult modify(const std::string &path, std::string content);
    /// @brief 将当前文档写回原路径，失败时保留未保存状态。
    FileResult save(const std::string &path);
    /// @brief 仅关闭匹配且已保存的文档，拒绝丢弃未保存的修改。
    FileResult close(const std::string &path);
    /// @brief 获取当前文本，关闭后为空。返回值仅在下次修改前有效。
    const std::string &content() const { return content_; }

private:
    TextStore &store_;
    std::optional<std::string> path_;
    std::string content_;
    bool is_dirty_ = false;
};

} // namespace codehub
