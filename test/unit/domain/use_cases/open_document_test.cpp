#include "domain/use_cases/open_document.hpp"
#include "../test_support.hpp"

#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>

namespace {

// 以内存文件替身提供可预测的读取结果，测试不访问真实文件系统。
class MemoryFileStorage final : public codehub::domain::ports::FileStorage {
public:
    explicit MemoryFileStorage(std::unordered_map<std::string, std::string> initial_files)
        : files_(std::move(initial_files)) {}

    codehub::domain::Result read(const codehub::domain::FilePath &path, std::string &content) const override {
        const auto file = files_.find(path.value());
        if (file == files_.end()) {
            return codehub::domain::Result::failure(
                {codehub::domain::ErrorCode::StorageReadFailed, "file could not be read"});
        }

        content = file->second;
        return codehub::domain::Result::success();
    }

    codehub::domain::Result write(const codehub::domain::FilePath &, std::string_view) override {
        return codehub::domain::Result::failure(
            {codehub::domain::ErrorCode::StorageWriteFailed, "write is not supported by this test double"});
    }

private:
    std::unordered_map<std::string, std::string> files_;
};

// 返回读取成功结果的替身，用于验证参数校验优先于存储读取错误。
class RejectingFileStorage final : public codehub::domain::ports::FileStorage {
public:
    codehub::domain::Result read(const codehub::domain::FilePath &, std::string &) const override {
        return codehub::domain::Result::failure(
            {codehub::domain::ErrorCode::StorageReadFailed, "read should not be used for an invalid path"});
    }

    codehub::domain::Result write(const codehub::domain::FilePath &, std::string_view) override {
        return codehub::domain::Result::success();
    }
};

// 验证打开已有文件会返回内容正确且 clean 的文档实体。
bool open_document_returns_loaded_clean_document() {
    MemoryFileStorage storage({{"documents/readme.md", "stored content"}});
    codehub::domain::use_cases::OpenDocumentUseCase opener(storage);
    std::optional<codehub::domain::Document> document;
    const codehub::domain::Result result = opener.execute("documents/readme.md", document);
    return result.is_success() && document.has_value() && document->path().value() == "documents/readme.md" &&
           document->content() == "stored content" && !document->is_dirty();
}

// 验证空文本是合法文档内容，打开后仍保持 clean 状态。
bool open_document_accepts_empty_content() {
    MemoryFileStorage storage({{"documents/empty.md", ""}});
    codehub::domain::use_cases::OpenDocumentUseCase opener(storage);
    std::optional<codehub::domain::Document> document;
    const codehub::domain::Result result = opener.execute("documents/empty.md", document);
    return result.is_success() && document.has_value() && document->content().empty() && !document->is_dirty();
}

// 验证空路径返回参数错误，并清空输出文档。
bool open_document_rejects_empty_path() {
    RejectingFileStorage storage;
    codehub::domain::use_cases::OpenDocumentUseCase opener(storage);
    std::optional<codehub::domain::Document> document;
    const codehub::domain::Result result = opener.execute("", document);
    return result.is_failure() && result.error().code == codehub::domain::ErrorCode::InvalidArgument &&
           !document.has_value();
}

// 验证存储读取失败会被公开结果传播，并清空原有输出文档。
bool open_document_propagates_read_failure_and_clears_output() {
    MemoryFileStorage storage({});
    codehub::domain::use_cases::OpenDocumentUseCase opener(storage);
    std::optional<codehub::domain::Document> document{
        codehub::domain::Document(codehub::domain::FilePath("documents/previous.md"), "previous")};
    const codehub::domain::Result result = opener.execute("documents/missing.md", document);
    return result.is_failure() && result.error().code == codehub::domain::ErrorCode::StorageReadFailed &&
           !document.has_value();
}

} // namespace

int main() {
    const codehub::test::TestCase tests[] = {
        {"OpenDocument loads a clean document", open_document_returns_loaded_clean_document},
        {"OpenDocument accepts empty content", open_document_accepts_empty_content},
        {"OpenDocument rejects an empty path", open_document_rejects_empty_path},
        {"OpenDocument propagates read failure", open_document_propagates_read_failure_and_clears_output},
    };
    return codehub::test::run_tests(tests, sizeof(tests) / sizeof(tests[0]));
}
