#pragma once

#include <QString>

// Who keeps a conversation: onyz-link the texts of a phone, and
// onyz-messages-accounts those of a messenger, whose ids begin with the
// service ("telegram:4711"). Both are spoken to in the same way.
struct Source {
    QString service;
    QString path;
    QString interface;
};

inline const Source TextSource{QStringLiteral("org.onyz.Link"), QStringLiteral("/org/onyz/Link/Messages"), QStringLiteral("org.onyz.Link.Messages")};
inline const Source MessengerSource{QStringLiteral("org.onyz.Messages.Accounts"), QStringLiteral("/org/onyz/Messages/Accounts"),
                                    QStringLiteral("org.onyz.Messages.Accounts")};

inline const Source &sourceOf(const QString &conversation)
{
    return conversation.contains(QLatin1Char(':')) ? MessengerSource : TextSource;
}
