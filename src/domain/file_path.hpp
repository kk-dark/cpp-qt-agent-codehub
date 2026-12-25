#pragma once

#include <string>
#include <string_view>

namespace codehub::domain {

/// @brief 文件路径值对象的校验错误。
enum class FilePathValidationError {
    None,
    Empty,
};

/// @brief 保存文件路径值，不执行文件系统访问。
class FilePath final {
public:
    /// @brief 使用非空路径创建值对象。
    /// @param path 待保存的文件路径。
    /// @throws std::invalid_argument 当路径为空时抛出。
    explicit FilePath(std::string path);

    /// @brief 校验文件路径是否满足非空约束。
    /// @param path 待校验的文件路径。
    /// @return 路径校验错误，非空路径返回 None。
    [[nodiscard]] static FilePathValidationError validate(std::string_view path) noexcept;

    /// @brief 返回保存的文件路径。
    /// @return 文件路径的只读引用。
    [[nodiscard]] const std::string &value() const noexcept;

private:
    std::string value_;
};

/// @brief 比较两个文件路径值对象是否相等。
/// @param left 左侧路径。
/// @param right 右侧路径。
/// @return 两个对象保存的路径完全相同时返回 true。
[[nodiscard]] bool operator==(const FilePath &left, const FilePath &right) noexcept;

/// @brief 比较两个文件路径值对象是否不相等。
/// @param left 左侧路径。
/// @param right 右侧路径。
/// @return 两个对象保存的路径不同时返回 true。
[[nodiscard]] bool operator!=(const FilePath &left, const FilePath &right) noexcept;

} // namespace codehub::domain
