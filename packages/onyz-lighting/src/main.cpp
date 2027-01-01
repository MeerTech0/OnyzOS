#include "lighting.h"

#include <QCoreApplication>

int main(int argc, char **argv)
{
    QCoreApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("onyz-lighting"));
    Lighting lighting;
    return app.exec();
}
