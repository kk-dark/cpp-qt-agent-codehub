#include <QCoreApplication>

/// @brief 创建最小 Qt 应用对象并正常退出。
int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);
    Q_UNUSED(app);
    return 0;
}
