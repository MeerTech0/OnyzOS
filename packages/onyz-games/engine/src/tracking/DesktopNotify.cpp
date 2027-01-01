#include "tracking/DesktopNotify.h"

#include <QProcess>
#include <QStandardPaths>

void DesktopNotify::send(const QString& title, const QString& body, const QString& image) {
  const QString program = QStandardPaths::findExecutable(QStringLiteral("notify-send"));
  if (program.isEmpty() || title.trimmed().isEmpty()) return;
  QStringList arguments{QStringLiteral("--app-name=Games"),
                        QStringLiteral("--hint=string:desktop-entry:org.onyz.games"),
                        QStringLiteral("--icon=") +
                            (image.isEmpty() ? QStringLiteral("onyz-games") : image),
                        QStringLiteral("--"), title.trimmed()};
  if (!body.trimmed().isEmpty()) arguments << body.trimmed();
  QProcess::startDetached(program, arguments);
}
