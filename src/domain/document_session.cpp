#include "document_session.hpp"

#include <string>
#include <utility>

namespace codehub {

FileResult DocumentSession::open(const std::string &path) {
    if (path_) {
        return FileResult::AlreadyOpen;
    }
    auto text = store_.read(path);
    if (!text) {
        return FileResult::StorageError;
    }
    path_ = path;
    content_ = std::move(*text);
    return FileResult::Success;
}

FileResult DocumentSession::modify(const std::string &path, std::string content) {
    if (path_ != path) {
        return FileResult::NotOpen;
    }
    content_ = std::move(content);
    is_dirty_ = true;
    return FileResult::Success;
}

FileResult DocumentSession::save(const std::string &path) {
    if (path_ != path) {
        return FileResult::NotOpen;
    }
    if (!store_.write(path, content_)) {
        return FileResult::StorageError;
    }
    is_dirty_ = false;
    return FileResult::Success;
}

FileResult DocumentSession::close(const std::string &path) {
    if (path_ != path) {
        return FileResult::NotOpen;
    }
    if (is_dirty_) {
        return FileResult::Unsaved;
    }
    path_.reset();
    content_.clear();
    return FileResult::Success;
}

} // namespace codehub
