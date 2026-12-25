#include "infrastructure/local_store.hpp"
#include "presentation/mcp_server.hpp"

#include <QByteArray>
#include <QCoreApplication>
#include <QDir>
#include <QStringList>

#include <iostream>
#include <string>

int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    const auto arguments = app.arguments();
    if (arguments.size() != 2 || arguments.at(1).isEmpty() || !QDir(arguments.at(1)).exists()) {
        std::cerr << "Usage: codehub_mcp <workspace-directory>\n";
        return 1;
    }

    codehub::LocalStore store(QDir(arguments.at(1)));
    codehub::DocumentSession session(store);
    codehub::McpServer server(session);
    std::string line;
    while (std::getline(std::cin, line)) {
        const auto reply = server.handle(QByteArray::fromStdString(line));
        if (!reply.isEmpty()) {
            std::cout << reply.toStdString() << '\n' << std::flush;
        }
    }
    return 0;
}
