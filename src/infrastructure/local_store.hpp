#pragma once

#include "domain/document_session.hpp"

#include <QDir>
#include <QString>

#include <optional>
#include <string>

namespace codehub {

/// @brief 限定在指定工作目录内的单线程 UTF-8 文件存储，不跟随符号链接。
class LocalStore final : public TextStore {
public:
    /// @brief 使用已存在的工作目录作为根目录。
    explicit LocalStore(const QDir &root) : m_root(root) {}
    /// @brief 读取根目录下的普通文件。非法文件名、非 UTF-8 文本或 I/O 失败时返回空 optional。
    std::optional<std::string> read(const std::string &path) override;
    /// @brief 通过临时文件提交修改，目标无效或提交失败时返回 false。
    bool write(const std::string &path, const std::string &content) override;

private:
    QString resolve(const std::string &path) const;
    QDir m_root;
};

} // namespace codehub
