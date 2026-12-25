#include "domain/document.hpp"
#include "domain/file_path.hpp"
#include "domain/result.hpp"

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
    return 0;
}
