// onyz-help: Help, the guides from help.onyz.io on this PC, and answers
// to questions about Onyz OS. Nothing goes online.
//
//   onyz-help                          the front page
//   onyz-help using/displays           a guide, by its address on the site
//   onyz-help using/displays#night-light   and a section of it
//   onyz-help https://help.onyz.io/de/using/displays/
//   onyz-help --ask "question"         what the search finds
//   onyz-help --topic ID               one of the search's topics
//
// One window: a second start hands what it was asked to the first.

#include <KDBusService>
#include <KWindowSystem>

#include <QCommandLineParser>
#include <QDebug>
#include <QGuiApplication>
#include <QIcon>
#include <QPointer>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QQuickStyle>
#include <QQuickWindow>

namespace
{
void describe(QCommandLineParser &parser)
{
    parser.setApplicationDescription(QStringLiteral("Onyz OS Help"));
    parser.addHelpOption();
    parser.addVersionOption();
    parser.addOption({QStringLiteral("ask"), QStringLiteral("Search for the answer to a question."), QStringLiteral("question")});
    parser.addOption({QStringLiteral("topic"), QStringLiteral("Open one topic of the search."), QStringLiteral("id")});
    parser.addPositionalArgument(QStringLiteral("article"), QStringLiteral("The guide to open, such as using/displays, or its address on help.onyz.io."),
                                 QStringLiteral("[article]"));
}

void handle(QQuickWindow *window, const QCommandLineParser &parser)
{
    QMetaObject::invokeMethod(window, "handle", parser.positionalArguments().value(0), parser.value(QStringLiteral("ask")),
                              parser.value(QStringLiteral("topic")));
}

void activate(QQuickWindow *window)
{
    if (window->visibility() == QWindow::Minimized) {
        window->showNormal();
    }
    window->show();
    window->raise();
    // A second start carries an activation token, which lets the window take
    // the focus from the app in front.
    KWindowSystem::updateStartupId(window);
    KWindowSystem::activateWindow(window);
    window->requestActivate();
}
}

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    // KDBusService takes the D-Bus name org.onyz.help from this domain
    // and name, the name in the desktop file.
    app.setOrganizationDomain(QStringLiteral("onyz.org"));
    app.setOrganizationName(QStringLiteral("onyz"));
    app.setApplicationName(QStringLiteral("help"));
    app.setApplicationDisplayName(QStringLiteral("Help"));
    app.setApplicationVersion(QStringLiteral(ONYZ_HELP_VERSION));
    app.setDesktopFileName(QStringLiteral("org.onyz.help"));
    app.setWindowIcon(QIcon::fromTheme(QStringLiteral("org.onyz.help")));

    QCommandLineParser parser;
    describe(parser);
    parser.process(app);

    KDBusService service(KDBusService::Unique);

    QQuickStyle::setStyle(QStringLiteral("Basic"));
    QQuickWindow::setDefaultAlphaBuffer(true);

    QQmlEngine engine;
    QObject::connect(&engine, &QQmlEngine::quit, &app, &QCoreApplication::quit, Qt::QueuedConnection);
    QPointer<QQuickWindow> window;
    QObject::connect(&service, &KDBusService::activateRequested, &app, [&window](const QStringList &arguments, const QString &) {
        if (!window) {
            return;
        }
        // parse, not process: a mistake in a second start must not end this
        // one.
        QCommandLineParser second;
        describe(second);
        if (second.parse(arguments)) {
            handle(window, second);
        }
        activate(window);
    });

    QQmlComponent home(&engine);
    QPointer<QObject> built;
    // Once the event loop runs, which quitting from here needs.
    QMetaObject::invokeMethod(&app, [&]() {
        home.loadFromModule("OnyzOS.Help", "Main");
        built = home.create();
        window = qobject_cast<QQuickWindow *>(built.data());
        if (!window) {
            qWarning().noquote() << home.errorString();
            QCoreApplication::exit(1);
            return;
        }
        QQmlEngine::setObjectOwnership(built, QQmlEngine::CppOwnership);
        handle(window, parser);
        window->show();
    }, Qt::QueuedConnection);
    const int code = app.exec();
    // The window goes while the engine is still whole.
    delete built;
    return code;
}
