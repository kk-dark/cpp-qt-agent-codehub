#include "domain/document.hpp"
#include "../test_support.hpp"

namespace {

// 验证新文档保存路径和初始内容，并保持 clean 状态。
bool new_document_stores_initial_state() {
    const codehub::domain::Document document(codehub::domain::FilePath("documents/readme.md"), "initial");
    return document.path().value() == "documents/readme.md" && document.content() == "initial" && !document.is_dirty();
}

// 验证修改内容后文档暴露新内容并标记为 dirty。
bool changed_document_is_dirty() {
    codehub::domain::Document document(codehub::domain::FilePath("documents/readme.md"), "initial");
    document.set_content("updated");
    return document.content() == "updated" && document.is_dirty();
}

// 验证 clean 文档设置相同内容时不会产生未保存修改。
bool setting_same_content_preserves_clean_state() {
    codehub::domain::Document document(codehub::domain::FilePath("documents/readme.md"), "initial");
    document.set_content("initial");
    return !document.is_dirty();
}

// 验证 dirty 文档重复设置相同内容时仍保持 dirty 状态。
bool setting_same_content_preserves_dirty_state() {
    codehub::domain::Document document(codehub::domain::FilePath("documents/readme.md"), "initial");
    document.set_content("updated");
    document.set_content("updated");
    return document.is_dirty();
}

} // namespace

int main() {
    const codehub::test::TestCase tests[] = {
        {"Document stores its initial state", new_document_stores_initial_state},
        {"Document becomes dirty after content changes", changed_document_is_dirty},
        {"Document remains clean when content is unchanged", setting_same_content_preserves_clean_state},
        {"Document remains dirty after repeating the same changed content", setting_same_content_preserves_dirty_state},
    };
    return codehub::test::run_tests(tests, sizeof(tests) / sizeof(tests[0]));
}
