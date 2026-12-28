#include "domain/document.hpp"
#include "domain/file_path.hpp"
#include "domain/ports/file_storage.hpp"
#include "domain/result.hpp"
#include "domain/use_cases/open_document.hpp"

#include <cstddef>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>

namespace {

class MemoryFileStorage final : public codehub::domain::ports::FileStorage {
public:
    explicit MemoryFileStorage(std::unordered_map<std::string, std::string> initial_files, bool fail_writes = false)
        : files_(std::move(initial_files)), fail_writes_(fail_writes) {}

    codehub::domain::Result read(const codehub::domain::FilePath &path, std::string &content) const override {
        ++read_count_;
        const auto file = files_.find(path.value());
        if (file == files_.end()) {
            return codehub::domain::Result::failure(
                {codehub::domain::ErrorCode::StorageReadFailed, "file could not be read"});
        }

        content = file->second;
        return codehub::domain::Result::success();
    }

    codehub::domain::Result write(const codehub::domain::FilePath &path, std::string_view content) override {
        if (fail_writes_) {
            return codehub::domain::Result::failure(
                {codehub::domain::ErrorCode::StorageWriteFailed, "file could not be written"});
        }

        files_[path.value()] = std::string(content);
        return codehub::domain::Result::success();
    }

    [[nodiscard]] const std::string &stored_content(const std::string &path) const { return files_.at(path); }

    [[nodiscard]] std::size_t read_count() const noexcept { return read_count_; }

private:
    std::unordered_map<std::string, std::string> files_;
    bool fail_writes_;
    mutable std::size_t read_count_{0};
};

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

bool new_document_stores_path_and_content() {
    const codehub::domain::Document document(codehub::domain::FilePath("documents/readme.md"), "initial");
    return document.path().value() == "documents/readme.md" && document.content() == "initial";
}

bool new_document_is_clean() {
    const codehub::domain::Document document(codehub::domain::FilePath("documents/readme.md"), "initial");
    return !document.is_dirty();
}

bool changed_document_is_dirty() {
    codehub::domain::Document document(codehub::domain::FilePath("documents/readme.md"), "initial");
    document.set_content("updated");
    return document.content() == "updated" && document.is_dirty();
}

bool setting_same_content_preserves_clean_state() {
    codehub::domain::Document document(codehub::domain::FilePath("documents/readme.md"), "initial");
    document.set_content("initial");
    return !document.is_dirty();
}

bool setting_same_content_preserves_dirty_state() {
    codehub::domain::Document document(codehub::domain::FilePath("documents/readme.md"), "initial");
    document.set_content("updated");
    document.set_content("updated");
    return document.is_dirty();
}

bool successful_result_has_no_error() {
    const codehub::domain::Result result = codehub::domain::Result::success();
    return result.is_success() && !result.is_failure() && result.error().code == codehub::domain::ErrorCode::None &&
           result.error().message.empty();
}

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

bool storage_error_codes_are_distinct() {
    return codehub::domain::ErrorCode::StorageReadFailed != codehub::domain::ErrorCode::StorageWriteFailed &&
           codehub::domain::ErrorCode::DocumentNotOpen != codehub::domain::ErrorCode::DocumentDirty;
}

bool file_storage_port_reads_through_memory_substitute() {
    MemoryFileStorage storage({{"documents/readme.md", "stored content"}});
    std::string content;
    const codehub::domain::Result result = storage.read(codehub::domain::FilePath("documents/readme.md"), content);
    return result.is_success() && content == "stored content";
}

bool file_storage_port_writes_through_memory_substitute() {
    MemoryFileStorage storage({});
    const codehub::domain::Result result =
        storage.write(codehub::domain::FilePath("documents/readme.md"), "new content");
    return result.is_success() && storage.stored_content("documents/readme.md") == "new content";
}

bool failed_file_storage_read_preserves_output_content() {
    MemoryFileStorage storage({});
    std::string content = "unchanged";
    const codehub::domain::Result result = storage.read(codehub::domain::FilePath("documents/missing.md"), content);
    return result.is_failure() && result.error().code == codehub::domain::ErrorCode::StorageReadFailed &&
           content == "unchanged";
}

bool failed_file_storage_write_returns_storage_error() {
    MemoryFileStorage storage({}, true);
    const codehub::domain::Result result =
        storage.write(codehub::domain::FilePath("documents/readme.md"), "new content");
    return result.is_failure() && result.error().code == codehub::domain::ErrorCode::StorageWriteFailed;
}

bool open_document_returns_loaded_clean_document() {
    MemoryFileStorage storage({{"documents/readme.md", "stored content"}});
    codehub::domain::use_cases::OpenDocumentUseCase opener(storage);
    std::optional<codehub::domain::Document> document;
    const codehub::domain::Result result = opener.execute("documents/readme.md", document);
    return result.is_success() && document.has_value() && document->path().value() == "documents/readme.md" &&
           document->content() == "stored content" && !document->is_dirty();
}

bool open_document_accepts_empty_content() {
    MemoryFileStorage storage({{"documents/empty.md", ""}});
    codehub::domain::use_cases::OpenDocumentUseCase opener(storage);
    std::optional<codehub::domain::Document> document;
    const codehub::domain::Result result = opener.execute("documents/empty.md", document);
    return result.is_success() && document.has_value() && document->content().empty() && !document->is_dirty();
}

bool open_document_rejects_empty_path_without_storage_access() {
    MemoryFileStorage storage({{"documents/readme.md", "stored content"}});
    codehub::domain::use_cases::OpenDocumentUseCase opener(storage);
    std::optional<codehub::domain::Document> document;
    const codehub::domain::Result result = opener.execute("", document);
    return result.is_failure() && result.error().code == codehub::domain::ErrorCode::InvalidArgument &&
           !document.has_value() && storage.read_count() == 0;
}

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
    if (!new_document_stores_path_and_content()) {
        return 5;
    }
    if (!new_document_is_clean()) {
        return 6;
    }
    if (!changed_document_is_dirty()) {
        return 7;
    }
    if (!setting_same_content_preserves_clean_state()) {
        return 8;
    }
    if (!setting_same_content_preserves_dirty_state()) {
        return 9;
    }
    if (!successful_result_has_no_error()) {
        return 10;
    }
    if (!failed_result_preserves_error_code_and_message()) {
        return 11;
    }
    if (!storage_error_codes_are_distinct()) {
        return 12;
    }
    if (!file_storage_port_reads_through_memory_substitute()) {
        return 13;
    }
    if (!file_storage_port_writes_through_memory_substitute()) {
        return 14;
    }
    if (!failed_file_storage_read_preserves_output_content()) {
        return 15;
    }
    if (!failed_file_storage_write_returns_storage_error()) {
        return 16;
    }
    if (!open_document_returns_loaded_clean_document()) {
        return 17;
    }
    if (!open_document_accepts_empty_content()) {
        return 18;
    }
    if (!open_document_rejects_empty_path_without_storage_access()) {
        return 19;
    }
    if (!open_document_propagates_read_failure_and_clears_output()) {
        return 20;
    }
    return 0;
}
