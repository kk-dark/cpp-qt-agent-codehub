#pragma once

#include "domain/document_session.hpp"

#include <QByteArray>

namespace codehub {

/// @brief 单线程 MCP 标准输入输出会话，借用的文档会话必须始终有效。
class McpServer {
public:
    /// @brief 绑定当前客户端的独立文档会话。
    explicit McpServer(DocumentSession &session) : m_session(session) {}
    /// @brief 处理一行 UTF-8 JSON-RPC，通知返回空字节串，错误以 JSON-RPC 或工具错误返回。
    QByteArray handle(const QByteArray &line);

private:
    DocumentSession &m_session;
    enum class Phase { Initial, AwaitingNotification, Ready };
    Phase m_phase = Phase::Initial;
};

} // namespace codehub
