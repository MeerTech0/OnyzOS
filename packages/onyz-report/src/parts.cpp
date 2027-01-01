#include "parts.h"

#include <QCoreApplication>
#include <QFileInfo>
#include <QVariantMap>

namespace Parts
{
const QList<Part> &all()
{
    static const QList<Part> parts{
        {QStringLiteral("files"), QStringLiteral(QT_TRANSLATE_NOOP("Parts", "Files")), {QStringLiteral("onyz-files")}, QStringLiteral("onyz-files")},
        {QStringLiteral("settings"), QStringLiteral(QT_TRANSLATE_NOOP("Parts", "Settings")), {QStringLiteral("onyz-settings")}, QStringLiteral("onyz-settings")},
        {QStringLiteral("store"), QStringLiteral(QT_TRANSLATE_NOOP("Parts", "Store")), {QStringLiteral("onyz-store"), QStringLiteral("packagekitd"), QStringLiteral("flatpak")},
         QStringLiteral("onyz-store")},
        {QStringLiteral("mail"), QStringLiteral(QT_TRANSLATE_NOOP("Parts", "Mail")),
         {QStringLiteral("onyz-mail"), QStringLiteral("evolution-source-registry"), QStringLiteral("evolution-addressbook-factory")},
         QStringLiteral("onyz-mail")},
        // Calendar means Mail's Calendar and the calendar that opens from
        // the taskbar's clock, so the taskbar's logs come with it too.
        {QStringLiteral("calendar"), QStringLiteral(QT_TRANSLATE_NOOP("Parts", "Calendar")),
         {QStringLiteral("onyz-calendar"), QStringLiteral("onyz-mail"), QStringLiteral("evolution-calendar-factory"), QStringLiteral("plasmashell"),
          QStringLiteral("kwin_wayland")},
         QStringLiteral("onyz-mail"),
         {QStringLiteral("onyz-mail"), QStringLiteral("plasmashell"), QStringLiteral("kwin_wayland")}},
        {QStringLiteral("remote"), QStringLiteral(QT_TRANSLATE_NOOP("Parts", "Remote")), {QStringLiteral("onyz-remote")}, QStringLiteral("onyz-remote")},
        {QStringLiteral("pdf"), QStringLiteral(QT_TRANSLATE_NOOP("Parts", "Reader")), {QStringLiteral("onyz-pdf")}, QStringLiteral("onyz-pdf")},
        {QStringLiteral("notes"), QStringLiteral(QT_TRANSLATE_NOOP("Parts", "Notes")), {QStringLiteral("onyz-notes")}, QStringLiteral("onyz-notes")},
        {QStringLiteral("messages"), QStringLiteral(QT_TRANSLATE_NOOP("Parts", "Messages")), {QStringLiteral("onyz-messages"), QStringLiteral("onyz-link")},
         QStringLiteral("onyz-messages")},
        {QStringLiteral("capture"), QStringLiteral(QT_TRANSLATE_NOOP("Parts", "Capture")), {QStringLiteral("onyz-capture"), QStringLiteral("onyz-screenshot")},
         QStringLiteral("onyz-capture")},
        {QStringLiteral("music"), QStringLiteral(QT_TRANSLATE_NOOP("Parts", "Music")), {QStringLiteral("onyz-music")}, QStringLiteral("onyz-music")},
        {QStringLiteral("pictures"), QStringLiteral(QT_TRANSLATE_NOOP("Parts", "Pictures")), {QStringLiteral("onyz-pictures")}, QStringLiteral("onyz-pictures")},
        {QStringLiteral("disks"), QStringLiteral(QT_TRANSLATE_NOOP("Parts", "Disks")), {QStringLiteral("onyz-disks")}, QStringLiteral("onyz-disks")},
        {QStringLiteral("videos"), QStringLiteral(QT_TRANSLATE_NOOP("Parts", "Videos")), {QStringLiteral("onyz-videos")}, QStringLiteral("onyz-videos")},
        {QStringLiteral("taskmanager"), QStringLiteral(QT_TRANSLATE_NOOP("Parts", "Task Manager")), {QStringLiteral("onyz-taskmanager")}, QStringLiteral("onyz-taskmanager")},
        {QStringLiteral("terminal"), QStringLiteral(QT_TRANSLATE_NOOP("Parts", "Terminal")), {QStringLiteral("onyz-terminal")}, QStringLiteral("onyz-terminal")},
        {QStringLiteral("office"), QStringLiteral(QT_TRANSLATE_NOOP("Parts", "Write and Tables")), {QStringLiteral("soffice.bin"), QStringLiteral("oosplash")},
         QStringLiteral("onyz-office")},
        {QStringLiteral("windows"), QStringLiteral(QT_TRANSLATE_NOOP("Parts", "Windows mode")),
         {QStringLiteral("onyz-winmode"), QStringLiteral("onyz-winmode-agent"), QStringLiteral("onyz-rdp"), QStringLiteral("wild-run"),
          QStringLiteral("onyz-appbridge")},
         QStringLiteral("onyz-winmode")},
        {QStringLiteral("desktop"), QStringLiteral(QT_TRANSLATE_NOOP("Parts", "Desktop, Start and taskbar")),
         {QStringLiteral("plasmashell"), QStringLiteral("kwin_wayland"), QStringLiteral("ksmserver"), QStringLiteral("startplasma-wayland")},
         QStringLiteral("onyz-shell")},
        {QStringLiteral("signin"), QStringLiteral(QT_TRANSLATE_NOOP("Parts", "Signing in and the lock screen")),
         {QStringLiteral("sddm"), QStringLiteral("sddm-greeter-qt6"), QStringLiteral("kscreenlocker_greet")}, QStringLiteral("onyz-branding")},
        {QStringLiteral("network"), QStringLiteral(QT_TRANSLATE_NOOP("Parts", "Wi-Fi and network")),
         {QStringLiteral("NetworkManager"), QStringLiteral("wpa_supplicant"), QStringLiteral("nm-applet")}, {}},
        {QStringLiteral("bluetooth"), QStringLiteral(QT_TRANSLATE_NOOP("Parts", "Bluetooth")), {QStringLiteral("bluetoothd")}, {}},
        {QStringLiteral("sound"), QStringLiteral(QT_TRANSLATE_NOOP("Parts", "Sound")),
         {QStringLiteral("pipewire"), QStringLiteral("wireplumber"), QStringLiteral("pipewire-pulse")}, {}},
        {QStringLiteral("updates"), QStringLiteral(QT_TRANSLATE_NOOP("Parts", "Updates")),
         {QStringLiteral("packagekitd"), QStringLiteral("unattended-upgrade"), QStringLiteral("apt"), QStringLiteral("apt-get"),
          QStringLiteral("onyz-store")},
         {}},
        {QStringLiteral("welcome"), QStringLiteral(QT_TRANSLATE_NOOP("Parts", "Welcome")), {QStringLiteral("onyz-welcome")}, QStringLiteral("onyz-welcome")},
        {QStringLiteral("system"), QStringLiteral(QT_TRANSLATE_NOOP("Parts", "Starting up, sleep or shutting down")), {}, {}},
        {QStringLiteral("other"), QStringLiteral(QT_TRANSLATE_NOOP("Parts", "Something else")), {}, {}},
    };
    return parts;
}

const Part &byId(const QString &id)
{
    for (const Part &part : all()) {
        if (part.id == id) {
            return part;
        }
    }
    return all().last();
}

bool known(const QString &id)
{
    for (const Part &part : all()) {
        if (part.id == id) {
            return true;
        }
    }
    return false;
}

const Part &byProgram(const QString &program)
{
    const QString name = QFileInfo(program).fileName();
    for (const Part &part : all()) {
        if (part.programs.contains(name) && !part.borrowed.contains(name)) {
            return part;
        }
    }
    return all().last();
}

QString shownName(const Part &part)
{
    return QCoreApplication::translate("Parts", part.name.toUtf8().constData());
}

QVariantList choices()
{
    QVariantList list;
    for (const Part &part : all()) {
        list.append(QVariantMap{{QStringLiteral("value"), part.id}, {QStringLiteral("text"), shownName(part)}});
    }
    return list;
}
}
