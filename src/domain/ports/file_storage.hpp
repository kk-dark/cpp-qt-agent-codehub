#pragma once

#include "domain/file_path.hpp"
#include "domain/result.hpp"

#include <string>
#include <string_view>

namespace codehub::domain::ports {

/// @brief 为 Domain 提供文本文件读取和写入能力的抽象端口。
///
/// FileStorage 只描述存储能力，不执行具体文件系统操作。读取失败时，
/// 实现不得修改调用方提供的输出内容。
class FileStorage {
public:
    /// @brief 销毁文件存储端口。
    virtual ~FileStorage() = default;

    /// @brief 读取指定路径的完整文本内容。
    /// @param path 待读取的文件路径。
    /// @param content 用于接收读取内容的输出字符串。
    /// @return 成功返回 Result::success()，失败返回包含存储错误的结果。
    /// @remarks 失败时不得修改 content。
    virtual Result read(const FilePath &path, std::string &content) const = 0;

    /// @brief 写入指定路径的完整文本内容。
    /// @param path 待写入的文件路径。
    /// @param content 待写入的文本内容，调用期间保持有效。
    /// @return 成功返回 Result::success()，失败返回包含存储错误的结果。
    virtual Result write(const FilePath &path, std::string_view content) = 0;
};

} // namespace codehub::domain::ports
