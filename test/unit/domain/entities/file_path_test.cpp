#include "domain/file_path.hpp"
#include "../test_support.hpp"

#include <stdexcept>

namespace {

// 验证合法路径会被原样保存，并且通过非空校验。
bool valid_path_is_stored() {
    const codehub::domain::FilePath path("documents/readme.md");
    return codehub::domain::FilePath::validate(path.value()) == codehub::domain::FilePathValidationError::None &&
           path.value() == "documents/readme.md";
}

// 验证空路径会被值对象识别为 Empty 边界错误。
bool empty_path_returns_validation_error() {
    return codehub::domain::FilePath::validate("") == codehub::domain::FilePathValidationError::Empty;
}

// 验证构造函数拒绝违反非空约束的路径。
bool empty_path_is_rejected_by_constructor() {
    try {
        const codehub::domain::FilePath path("");
        static_cast<void>(path);
    } catch (const std::invalid_argument &) {
        return true;
    }
    return false;
}

// 验证相同路径相等，不同路径不相等。
bool same_paths_compare_equal() {
    const codehub::domain::FilePath left("documents/readme.md");
    const codehub::domain::FilePath right("documents/readme.md");
    const codehub::domain::FilePath different("documents/other.md");
    return left == right && left != different;
}

} // namespace

int main() {
    const codehub::test::TestCase tests[] = {
        {"FilePath stores a valid path", valid_path_is_stored},
        {"FilePath validates an empty path", empty_path_returns_validation_error},
        {"FilePath rejects an empty path in its constructor", empty_path_is_rejected_by_constructor},
        {"FilePath compares path values", same_paths_compare_equal},
    };
    return codehub::test::run_tests(tests, sizeof(tests) / sizeof(tests[0]));
}
