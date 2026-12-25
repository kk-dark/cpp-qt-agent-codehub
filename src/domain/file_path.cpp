#include "domain/file_path.hpp"

#include <stdexcept>
#include <utility>

namespace codehub::domain {

FilePath::FilePath(std::string path) : value_(std::move(path)) {
    if (validate(value_) != FilePathValidationError::None) {
        throw std::invalid_argument("file path must not be empty");
    }
}

FilePathValidationError FilePath::validate(std::string_view path) noexcept {
    if (path.empty()) {
        return FilePathValidationError::Empty;
    }
    return FilePathValidationError::None;
}

const std::string &FilePath::value() const noexcept {
    return value_;
}

bool operator==(const FilePath &left, const FilePath &right) noexcept {
    return left.value() == right.value();
}

bool operator!=(const FilePath &left, const FilePath &right) noexcept {
    return !(left == right);
}

} // namespace codehub::domain
