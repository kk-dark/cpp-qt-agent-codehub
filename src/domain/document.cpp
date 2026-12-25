#include "domain/document.hpp"

#include <utility>

namespace codehub::domain {

class Document::Impl {
public:
    Impl(FilePath document_path, std::string document_content)
        : path(std::move(document_path)), content(std::move(document_content)) {}

    FilePath path;
    std::string content;
    bool dirty{false};
};

Document::Document(FilePath path, std::string content)
    : impl_(std::make_unique<Impl>(std::move(path), std::move(content))) {}

Document::~Document() = default;

Document::Document(const Document &other) : impl_(std::make_unique<Impl>(*other.impl_)) {}

Document &Document::operator=(const Document &other) {
    if (this != &other) {
        *impl_ = *other.impl_;
    }
    return *this;
}

Document::Document(Document &&other) noexcept = default;

Document &Document::operator=(Document &&other) noexcept = default;

const FilePath &Document::path() const noexcept {
    return impl_->path;
}

const std::string &Document::content() const noexcept {
    return impl_->content;
}

bool Document::is_dirty() const noexcept {
    return impl_->dirty;
}

void Document::set_content(std::string content) {
    if (impl_->content == content) {
        return;
    }

    impl_->content = std::move(content);
    impl_->dirty = true;
}

} // namespace codehub::domain
