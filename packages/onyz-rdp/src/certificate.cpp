#include "certificate.h"

#include <QDBusMessage>
#include <QDBusPendingReply>
#include <QDebug>
#include <QThread>

namespace
{
// PowerShell in a Windows that has just started can take half a minute.
constexpr int answerWithinMs = 45000;
}

QDBusPendingCall certificate::ask(const QByteArray &sha256, const QDBusConnection &bus)
{
    QDBusMessage message = QDBusMessage::createMethodCall(QStringLiteral("org.onyz.WindowsMode1"), QStringLiteral("/org/onyz/WindowsMode1"),
                                                          QStringLiteral("org.onyz.WindowsMode1.Host"), QStringLiteral("KnowsCertificate"));
    message << QString::fromLatin1(sha256);
    return bus.asyncCall(message, answerWithinMs);
}

bool certificate::isWindowsOwn(const QDBusPendingCall &answer)
{
    const QDBusPendingReply<QString> reply = answer;
    if (!reply.isFinished()) {
        return false;
    }
    if (reply.isError()) {
        qWarning("onyz-rdp: Windows mode couldn't say whose certificate it is: %s", qPrintable(reply.error().message()));
        return false;
    }
    if (reply.value() != QLatin1String("yes")) {
        qWarning("onyz-rdp: Windows doesn't know the certificate; refused");
        return false;
    }
    qInfo("onyz-rdp: Windows says the new certificate is its own");
    return true;
}

bool certificate::waitForOwn(const QByteArray &sha256, const std::function<bool()> &stopped, const QDBusConnection &bus)
{
    const QDBusPendingCall answer = ask(sha256, bus);
    while (!answer.isFinished()) {
        if (stopped && stopped()) {
            return false;
        }
        QThread::msleep(20);
    }
    return isWindowsOwn(answer);
}
