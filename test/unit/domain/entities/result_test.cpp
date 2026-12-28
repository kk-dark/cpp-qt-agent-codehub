#include "domain/result.hpp"
#include "../test_support.hpp"

namespace {

// 验证成功结果具有成功状态、无错误码和空错误消息。
bool successful_result_has_no_error() {
    const codehub::domain::Result result = codehub::domain::Result::success();
    return result.is_success() && !result.is_failure() && result.error().code == codehub::domain::ErrorCode::None &&
           result.error().message.empty();
}

// 验证失败结果保留调用方提供的错误码和稳定描述。
bool failed_result_preserves_error_code_and_message() {
    const codehub::domain::Error error{
        codehub::domain::ErrorCode::InvalidArgument,
        "document path must not be empty",
    };
    const codehub::domain::Result result = codehub::domain::Result::failure(error);
    return result.is_failure() && !result.is_success() &&
           result.error().code == codehub::domain::ErrorCode::InvalidArgument &&
           result.error().message == "document path must not be empty";
}

// 验证不同存储错误和文档状态错误保持可区分的公开错误码。
bool domain_error_codes_are_distinct() {
    return codehub::domain::ErrorCode::StorageReadFailed != codehub::domain::ErrorCode::StorageWriteFailed &&
           codehub::domain::ErrorCode::DocumentNotOpen != codehub::domain::ErrorCode::DocumentDirty;
}

} // namespace

int main() {
    const codehub::test::TestCase tests[] = {
        {"Result success has no error", successful_result_has_no_error},
        {"Result failure preserves its error", failed_result_preserves_error_code_and_message},
        {"Domain error codes are distinct", domain_error_codes_are_distinct},
    };
    return codehub::test::run_tests(tests, sizeof(tests) / sizeof(tests[0]));
}
