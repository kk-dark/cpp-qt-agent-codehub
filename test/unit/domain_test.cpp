#include "domain/file_path.hpp"

#include <stdexcept>

namespace {

bool valid_path_is_stored() {
    const codehub::domain::FilePath path("documents/readme.md");
    return codehub::domain::FilePath::validate(path.value()) == codehub::domain::FilePathValidationError::None &&
           path.value() == "documents/readme.md";
}

bool empty_path_returns_validation_error() {
    return codehub::domain::FilePath::validate("") == codehub::domain::FilePathValidationError::Empty;
}

bool empty_path_is_rejected_by_constructor() {
    try {
        const codehub::domain::FilePath path("");
    } catch (const std::invalid_argument &) {
        return true;
    }
    return false;
}

bool same_paths_compare_equal() {
    const codehub::domain::FilePath left("documents/readme.md");
    const codehub::domain::FilePath right("documents/readme.md");
    const codehub::domain::FilePath different("documents/other.md");
    return left == right && left != different;
}

} // namespace

int main() {
    if (!valid_path_is_stored()) {
        return 1;
    }
    if (!empty_path_returns_validation_error()) {
        return 2;
    }
    if (!empty_path_is_rejected_by_constructor()) {
        return 3;
    }
    if (!same_paths_compare_equal()) {
        return 4;
    }
    return 0;
}
