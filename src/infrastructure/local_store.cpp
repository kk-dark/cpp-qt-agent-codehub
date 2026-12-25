#include "local_store.hpp"

#include <QFile>
#include <QFileInfo>
#include <QSaveFile>

#include <optional>
#include <string>

namespace codehub {

QString LocalStore::resolve(const std::string &path) const {
    const auto name = QString::fromStdString(path);
    if (name.isEmpty() || name.contains('/') || name.contains('\\') || name.contains(':') ||
        name.contains(QChar::Null)) {
        return {};
    }
    const QFileInfo target(m_root, name);
    if (target.isSymLink() || !target.isFile()) {
        return {};
    }
    return target.absoluteFilePath();
}

std::optional<std::string> LocalStore::read(const std::string &path) {
    const auto fileName = resolve(path);
    QFile file(fileName);
    if (fileName.isEmpty() || !file.open(QIODevice::ReadOnly)) {
        return std::nullopt;
    }
    const auto bytes = file.readAll();
    if (file.error() != QFile::NoError || QString::fromUtf8(bytes).toUtf8() != bytes) {
        return std::nullopt;
    }
    return bytes.toStdString();
}

bool LocalStore::write(const std::string &path, const std::string &content) {
    const auto fileName = resolve(path);
    QSaveFile file(fileName);
    const auto bytes = QByteArray::fromStdString(content);
    return !fileName.isEmpty() && file.open(QIODevice::WriteOnly) && file.write(bytes) == bytes.size() && file.commit();
}

} // namespace codehub
