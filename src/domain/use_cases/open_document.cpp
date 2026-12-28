#include "domain/use_cases/open_document.hpp"

#include <string>
#include <utility>

namespace codehub::domain::use_cases {

OpenDocumentUseCase::OpenDocumentUseCase(ports::FileStorage &storage) noexcept : storage_(storage) {}

Result OpenDocumentUseCase::execute(std::string_view path, std::optional<Document> &document) const {
    document.reset();

    if (path.empty()) {
        return Result::failure({ErrorCode::InvalidArgument, "document path must not be empty"});
    }

    FilePath file_path{std::string(path)};
    std::string content;
    const Result read_result = storage_.read(file_path, content);
    if (read_result.is_failure()) {
        return read_result;
    }

    document.emplace(std::move(file_path), std::move(content));
    return Result::success();
}

} // namespace codehub::domain::use_cases
