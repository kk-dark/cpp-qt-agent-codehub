#include "domain/result.hpp"

#include <memory>
#include <utility>

namespace codehub::domain {

class Result::Impl {
public:
    explicit Impl(Error result_error) : error(std::move(result_error)) {}

    Error error;
};

Result::Result(Error error) : impl_(std::make_unique<Impl>(std::move(error))) {}

Result::~Result() = default;

Result::Result(const Result &other) : impl_(std::make_unique<Impl>(*other.impl_)) {}

Result &Result::operator=(const Result &other) {
    if (this != &other) {
        *impl_ = *other.impl_;
    }
    return *this;
}

Result::Result(Result &&other) noexcept = default;

Result &Result::operator=(Result &&other) noexcept = default;

Result Result::success() {
    return Result(Error{});
}

Result Result::failure(Error error) {
    return Result(std::move(error));
}

bool Result::is_success() const noexcept {
    return impl_->error.code == ErrorCode::None;
}

bool Result::is_failure() const noexcept {
    return !is_success();
}

const Error &Result::error() const noexcept {
    return impl_->error;
}

} // namespace codehub::domain
