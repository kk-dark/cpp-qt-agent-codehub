#include "mcp_server.hpp"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QStringList>

namespace codehub {
namespace {

const QStringList kFileTools{"open_file", "modify_file", "save_file", "close_file"};

QJsonArray listTools() {
    QJsonArray tools;
    for (const auto &name : kFileTools) {
        QJsonObject properties{{"path", QJsonObject{{"type", "string"},
                                                    {"minLength", 1},
                                                    {"description", "File name relative to the workspace"}}}};
        QJsonArray required{"path"};
        if (name == "modify_file") {
            properties.insert("content", QJsonObject{{"type", "string"}});
            required.append("content");
        }
        const QJsonObject schema{
            {"type", "object"}, {"properties", properties}, {"required", required}, {"additionalProperties", false}};
        tools.append(QJsonObject{{"name", name}, {"inputSchema", schema}});
    }
    return tools;
}

QByteArray response(const QJsonValue &id, const QJsonObject &result, bool isError = false) {
    const QJsonObject envelope{{"jsonrpc", "2.0"}, {"id", id}, {isError ? "error" : "result", result}};
    return QJsonDocument(envelope).toJson(QJsonDocument::Compact);
}

QByteArray error(const QJsonValue &id, int code, const QString &message) {
    return response(id, {{"code", code}, {"message", message}}, true);
}

QString errorText(FileResult status) {
    switch (status) {
    case FileResult::NotOpen:
        return QStringLiteral("not_open");
    case FileResult::AlreadyOpen:
        return QStringLiteral("already_open");
    case FileResult::Unsaved:
        return QStringLiteral("unsaved_changes");
    case FileResult::StorageError:
        return QStringLiteral("storage_error");
    case FileResult::Success:
        return {};
    }
    return QStringLiteral("internal_error");
}

QByteArray callTool(DocumentSession &session, const QJsonValue &id, const QJsonObject &params) {
    const auto name = params["name"].toString();
    const auto args = params["arguments"].toObject();
    const auto path = args["path"].toString().toStdString();
    const bool isModify = name == "modify_file";
    if (path.empty() || args.size() != (isModify ? 2 : 1) || (isModify && !args["content"].isString())) {
        return error(id, -32602, QStringLiteral("Invalid tool arguments"));
    }

    QJsonObject fields{{"path", args["path"]}};
    FileResult status;
    if (name == "open_file") {
        status = session.open(path);
        if (status == FileResult::Success) {
            fields.insert("content", QString::fromStdString(session.content()));
        }
    } else if (isModify) {
        status = session.modify(path, args["content"].toString().toStdString());
        fields.insert("dirty", true);
    } else if (name == "save_file") {
        status = session.save(path);
        fields.insert("dirty", false);
        fields.insert("saved", true);
    } else if (name == "close_file") {
        status = session.close(path);
        fields.insert("closed", true);
    } else {
        return error(id, -32602, QStringLiteral("Unknown tool"));
    }

    const bool hasFailed = status != FileResult::Success;
    const auto text =
        hasFailed ? errorText(status) : QString::fromUtf8(QJsonDocument(fields).toJson(QJsonDocument::Compact));
    const QJsonArray content{QJsonObject{{"type", "text"}, {"text", text}}};
    QJsonObject result{{"isError", hasFailed}, {"content", content}};
    if (!hasFailed) {
        result.insert("structuredContent", fields);
    }
    return response(id, result);
}

} // namespace

QByteArray McpServer::handle(const QByteArray &line) {
    QJsonParseError parseError;
    const auto document = QJsonDocument::fromJson(line, &parseError);
    if (parseError.error != QJsonParseError::NoError) {
        return error(QJsonValue::Null, -32700, QStringLiteral("Parse error"));
    }
    const auto request = document.object();
    const auto id = request["id"];
    const auto method = request["method"].toString();
    if (request["jsonrpc"] != "2.0" || method.isEmpty() || !(id.isUndefined() || id.isString() || id.isDouble())) {
        return error(QJsonValue::Null, -32600, QStringLiteral("Invalid Request"));
    }
    if (id.isUndefined()) {
        if (method == "notifications/initialized" && m_phase == Phase::AwaitingNotification) {
            m_phase = Phase::Ready;
        }
        return {};
    }
    if (method == "ping") {
        return response(id, {});
    }
    if (method == "initialize" && m_phase == Phase::Initial) {
        const auto params = request["params"].toObject();
        if (!params["protocolVersion"].isString() || !params["capabilities"].isObject() ||
            !params["clientInfo"].isObject()) {
            return error(id, -32602, QStringLiteral("Invalid initialization parameters"));
        }
        m_phase = Phase::AwaitingNotification;
        const QJsonObject capabilities{{"tools", QJsonObject{}}};
        const QJsonObject serverInfo{{"name", "codehub"}, {"version", "0.1.0"}};
        return response(
            id, {{"protocolVersion", "2025-06-18"}, {"capabilities", capabilities}, {"serverInfo", serverInfo}});
    }
    if (m_phase != Phase::Ready) {
        return error(id, -32600, QStringLiteral("Initialize first"));
    }
    if (method == "tools/list") {
        return response(id, {{"tools", listTools()}});
    }
    if (method == "tools/call") {
        return callTool(m_session, id, request["params"].toObject());
    }
    return error(id, -32601, QStringLiteral("Method not found"));
}

} // namespace codehub
