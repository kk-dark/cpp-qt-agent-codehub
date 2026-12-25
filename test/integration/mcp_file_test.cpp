#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QProcess>
#include <QTemporaryDir>
#include <QtTest>

class McpFileTest final : public QObject {
    Q_OBJECT

private:
    QTemporaryDir m_workspace;
    QProcess m_server;
    int m_requestId = 0;

    QJsonObject request(const QString &method, const QJsonObject &params) {
        const QJsonObject message{{"jsonrpc", "2.0"}, {"id", ++m_requestId}, {"method", method}, {"params", params}};
        m_server.write(QJsonDocument(message).toJson(QJsonDocument::Compact) + '\n');
        while (!m_server.canReadLine()) {
            if (!m_server.waitForReadyRead(3000)) {
                QTest::qFail("No MCP reply", __FILE__, __LINE__);
                return {};
            }
        }
        const auto reply = QJsonDocument::fromJson(m_server.readLine()).object();
        if (reply["jsonrpc"] != "2.0" || reply["id"] != m_requestId) {
            QTest::qFail("Invalid JSON-RPC envelope or mismatched id", __FILE__, __LINE__);
        }
        return reply;
    }

    QJsonObject call(const QString &tool, const QJsonObject &arguments) {
        return request("tools/call", {{"name", tool}, {"arguments", arguments}});
    }

    QJsonValue successfulCall(const QString &tool, const QJsonObject &arguments) {
        const auto reply = call(tool, arguments);
        const auto result = reply["result"];
        if (reply.contains("error") || result["isError"] != QJsonValue(false) ||
            result["content"][0]["type"] != "text" || !result["structuredContent"].isObject()) {
            QTest::qFail(qPrintable(tool + " did not return a successful tool result"), __FILE__, __LINE__);
        }
        return result["structuredContent"];
    }

    void checkToolError(const QJsonObject &reply, const QString &message) {
        QVERIFY(!reply.contains("error"));
        QCOMPARE(reply["result"]["isError"], QJsonValue(true));
        QCOMPARE(reply["result"]["content"][0]["type"].toString(), QStringLiteral("text"));
        QCOMPARE(reply["result"]["content"][0]["text"].toString(), message);
    }

private slots:
    void init() {
        QVERIFY(m_workspace.isValid());
        m_server.start(qEnvironmentVariable("CODEHUB_MCP"), {m_workspace.path()});
        QVERIFY(m_server.waitForStarted());
        const auto reply = request("initialize", {{"protocolVersion", "2025-06-18"},
                                                  {"clientInfo", QJsonObject{{"name", "agent-test"}, {"version", "1"}}},
                                                  {"capabilities", QJsonObject{}}});
        QCOMPARE(reply["result"]["protocolVersion"].toString(), QStringLiteral("2025-06-18"));
        QVERIFY(reply["result"]["capabilities"]["tools"].isObject());
        m_server.write(R"({"jsonrpc":"2.0","method":"notifications/initialized"})"
                       "\n");
    }

    void cleanup() {
        m_server.closeWriteChannel();
        if (m_server.state() != QProcess::NotRunning) {
            QVERIFY(m_server.waitForFinished(3000));
        }
        QCOMPARE(m_server.exitStatus(), QProcess::NormalExit);
        QCOMPARE(m_server.exitCode(), 0);
    }

    void fileLifecycle() {
        const auto tools = request("tools/list", {}).value("result")["tools"].toArray();
        QStringList names;
        for (const auto &tool : tools) {
            names.append(tool["name"].toString());
        }
        for (const auto &name : {"open_file", "modify_file", "save_file", "close_file"}) {
            QVERIFY2(names.contains(name), name);
        }

        const QString path = QStringLiteral("文档 1.txt");
        QFile file(m_workspace.filePath(path));
        QVERIFY(file.open(QIODevice::WriteOnly));
        QCOMPARE(file.write("original"), 8);
        file.close();

        const QJsonObject target{{"path", path}};
        const auto opened = successfulCall("open_file", target);
        QCOMPARE(opened["path"].toString(), path);
        QCOMPARE(opened["content"].toString(), QStringLiteral("original"));

        const QString edited = QStringLiteral("新内容\n\"MCP\" 📝\n");
        const auto modified = successfulCall("modify_file", {{"path", path}, {"content", edited}});
        QCOMPARE(modified["dirty"], QJsonValue(true));
        QVERIFY(file.open(QIODevice::ReadOnly));
        QCOMPARE(file.readAll(), QByteArray("original"));
        file.close();

        const auto saved = successfulCall("save_file", target);
        QCOMPARE(saved["dirty"], QJsonValue(false));
        QCOMPARE(saved["saved"], QJsonValue(true));
        QVERIFY(file.open(QIODevice::ReadOnly));
        QCOMPARE(file.readAll(), edited.toUtf8());
        file.close();
    }

    void closeFile() {
        const auto tools = request("tools/list", {}).value("result")["tools"].toArray();
        QJsonObject closeTool;
        for (const auto &tool : tools) {
            if (tool["name"] == "close_file") {
                closeTool = tool.toObject();
            }
        }
        QVERIFY(!closeTool.isEmpty());
        const auto inputSchema = closeTool.value("inputSchema").toObject();
        QCOMPARE(inputSchema.value("required").toArray().first().toString(), QStringLiteral("path"));

        const QJsonObject cleanTarget{{"path", "clean-close.txt"}};
        QFile cleanFile(m_workspace.filePath("clean-close.txt"));
        QVERIFY(cleanFile.open(QIODevice::WriteOnly));
        QCOMPARE(cleanFile.write("clean"), 5);
        cleanFile.close();
        successfulCall("open_file", cleanTarget);
        QCOMPARE(successfulCall("close_file", cleanTarget)["closed"], QJsonValue(true));
        checkToolError(call("close_file", cleanTarget), QStringLiteral("not_open"));

        const QJsonObject dirtyTarget{{"path", "dirty-close.txt"}};
        QFile dirtyFile(m_workspace.filePath("dirty-close.txt"));
        QVERIFY(dirtyFile.open(QIODevice::WriteOnly));
        QCOMPARE(dirtyFile.write("before"), 6);
        dirtyFile.close();
        successfulCall("open_file", dirtyTarget);
        successfulCall("modify_file", {{"path", "dirty-close.txt"}, {"content", "after"}});
        checkToolError(call("close_file", dirtyTarget), QStringLiteral("unsaved_changes"));
        successfulCall("save_file", dirtyTarget);
        QCOMPARE(successfulCall("close_file", dirtyTarget)["closed"], QJsonValue(true));
    }

    void invalidParameters() {
        const auto missing = call("open_file", {});
        QCOMPARE(missing["error"]["code"].toInt(), -32602);
        QVERIFY(!missing.contains("result"));
        const auto wrongType = call("modify_file", {{"path", "note.txt"}, {"content", 42}});
        QCOMPARE(wrongType["error"]["code"].toInt(), -32602);

        QFile file(m_workspace.filePath("note.txt"));
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.close();
        const QJsonObject target{{"path", "note.txt"}};
        successfulCall("open_file", target);
        const auto unknown = call("unknown_tool", target);
        QCOMPARE(unknown["error"]["code"].toInt(), -32602);
        QCOMPARE(successfulCall("close_file", target)["closed"], QJsonValue(true));
    }

    void missingFile() {
        const QJsonObject target{{"path", "missing.txt"}};
        checkToolError(call("open_file", target), QStringLiteral("storage_error"));
        checkToolError(call("save_file", target), QStringLiteral("not_open"));
        QVERIFY(!QFile::exists(m_workspace.filePath("missing.txt")));
    }

    void rejectsAbsolutePath() {
        QTemporaryDir outside;
        QVERIFY(outside.isValid());
        QFile file(outside.filePath("outside.txt"));
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.close();
        checkToolError(call("open_file", {{"path", file.fileName()}}), QStringLiteral("storage_error"));
    }

    void failedSaveKeepsEdits() {
        const QJsonObject target{{"path", "retry.txt"}};
        QFile file(m_workspace.filePath("retry.txt"));
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.close();
        const auto opened = call("open_file", target);
        QCOMPARE(opened["result"]["structuredContent"]["content"], QJsonValue(QStringLiteral("")));
        const auto changed = call("modify_file", {{"path", "retry.txt"}, {"content", "keep me"}});
        QCOMPARE(changed["result"]["isError"], QJsonValue(false));

        // 使目标消失，避免依赖当前用户能否绕过只读权限。
        QVERIFY(file.remove());
        checkToolError(call("save_file", target), QStringLiteral("storage_error"));
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.close();
        const auto saved = call("save_file", target);
        QCOMPARE(saved["result"]["structuredContent"]["saved"], QJsonValue(true));
        QVERIFY(file.open(QIODevice::ReadOnly));
        QCOMPARE(file.readAll(), QByteArray("keep me"));
    }
};

QTEST_GUILESS_MAIN(McpFileTest)
#include "mcp_file_test.moc"
