// onyz-recovery: start-up recovery (RecoveryStartup.dc,
// RecoveryStartupMore.dc). The recovery system's live session runs it
// alone in KWin, full screen, when started with onyz.mode=recovery.

#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickStyle>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("onyz-recovery"));
    app.setDesktopFileName(QStringLiteral("org.onyz.recovery"));
    QQuickStyle::setStyle(QStringLiteral("Basic"));

    QQmlApplicationEngine engine;
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreationFailed, &app, [] { QCoreApplication::exit(1); }, Qt::QueuedConnection);
    engine.loadFromModule("OnyzOS.Recovery", "Main");
    return app.exec();
}
