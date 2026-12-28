#include "domain/ports/file_storage.hpp"
#include "../test_support.hpp"

#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>

namespace {

// 以内存数据替代真实文件系统，验证 FileStorage 端口的公开读写契约。
class MemoryFileStorage final : public codehub::domain::ports::FileStorage {
public:
    explicit MemoryFileStorage(std::unordered_map<std::string, std::string> initial_files, bool fail_writes = false)
        : files_(std::move(initial_files)), fail_writes_(fail_writes) {}

    codehub::domain::Result read(const codehub::domain::FilePath &path, std::string &content) const override {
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

private:
    std::unordered_map<std::string, std::string> files_;
    bool fail_writes_;
};

// 验证从内存替身读取已存在文件时返回内容和成功结果。
bool file_storage_reads_existing_content() {
    MemoryFileStorage storage({{"documents/readme.md", "stored content"}});
    std::string content;
    const codehub::domain::Result result = storage.read(codehub::domain::FilePath("documents/readme.md"), content);
    return result.is_success() && content == "stored content";
}

// 验证写入后通过公开 read 接口可以读取刚写入的内容。
bool file_storage_reads_content_after_write() {
    MemoryFileStorage storage({});
    const codehub::domain::Result write_result =
        storage.write(codehub::domain::FilePath("documents/readme.md"), "new content");
    std::string content;
    const codehub::domain::Result read_result = storage.read(codehub::domain::FilePath("documents/readme.md"), content);
    return write_result.is_success() && read_result.is_success() && content == "new content";
}

// 验证读取失败时返回存储错误，并保留调用方原有输出内容。
bool file_storage_preserves_output_on_read_failure() {
    MemoryFileStorage storage({});
    std::string content = "unchanged";
    const codehub::domain::Result result = storage.read(codehub::domain::FilePath("documents/missing.md"), content);
    return result.is_failure() && result.error().code == codehub::domain::ErrorCode::StorageReadFailed &&
           content == "unchanged";
}

// 验证写入失败时返回稳定的存储写入错误码。
bool file_storage_reports_write_failure() {
    MemoryFileStorage storage({}, true);
    const codehub::domain::Result result =
        storage.write(codehub::domain::FilePath("documents/readme.md"), "new content");
    return result.is_failure() && result.error().code == codehub::domain::ErrorCode::StorageWriteFailed;
}

} // namespace

int main() {
    const codehub::test::TestCase tests[] = {
        {"FileStorage reads existing content", file_storage_reads_existing_content},
        {"FileStorage exposes written content through read", file_storage_reads_content_after_write},
        {"FileStorage preserves output on read failure", file_storage_preserves_output_on_read_failure},
        {"FileStorage reports write failure", file_storage_reports_write_failure},
    };
    return codehub::test::run_tests(tests, sizeof(tests) / sizeof(tests[0]));
}
