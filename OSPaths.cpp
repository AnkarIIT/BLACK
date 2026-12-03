#include "OSPaths.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QTemporaryFile>
#include <QSaveFile>
#include <QProcess>
#include <QStandardPaths>
#include <QDesktopServices>
#include <QUrl>
#include <QByteArray>
#include <QDebug>
#include <QtGlobal>

#if !defined(Q_OS_WIN)
#include <fcntl.h>
#include <unistd.h>
#endif

QString OSPaths::browserProfilePath(const QString &browserName)
{
    const QString lower = browserName.toLower();
#if defined(Q_OS_WIN)
    const QString localAppData = qgetenv("LOCALAPPDATA");
    if (lower == QLatin1String("chrome"))
        return localAppData + QStringLiteral("/Google/Chrome/User Data/Default");
    if (lower == QLatin1String("edge"))
        return localAppData + QStringLiteral("/Microsoft/Edge/User Data/Default");
    if (lower == QLatin1String("brave"))
        return localAppData + QStringLiteral("/BraveSoftware/Brave-Browser/User Data/Default");
    if (lower == QLatin1String("vivaldi"))
        return localAppData + QStringLiteral("/Vivaldi/User Data/Default");
#elif defined(Q_OS_MAC)
    const QString home = QDir::homePath() + QStringLiteral("/Library/Application Support");
    if (lower == QLatin1String("chrome"))
        return home + QStringLiteral("/Google/Chrome/Default");
    if (lower == QLatin1String("edge"))
        return home + QStringLiteral("/Microsoft Edge/Default");
    if (lower == QLatin1String("brave"))
        return home + QStringLiteral("/BraveSoftware/Brave-Browser/Default");
    if (lower == QLatin1String("vivaldi"))
        return home + QStringLiteral("/Vivaldi/Default");
#elif defined(Q_OS_LINUX)
    const QString config = QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation);
    if (lower == QLatin1String("chrome"))
        return config + QStringLiteral("/google-chrome/Default");
    if (lower == QLatin1String("edge"))
        return config + QStringLiteral("/microsoft-edge/Default");
    if (lower == QLatin1String("brave"))
        return config + QStringLiteral("/BraveSoftware/Brave-Browser/Default");
    if (lower == QLatin1String("vivaldi"))
        return config + QStringLiteral("/vivaldi/Default");
#endif
    return QString();
}

void OSPaths::showInFileManager(const QString &filePath)
{
    const QFileInfo info(filePath);
    if (!info.exists())
        return;

#if defined(Q_OS_WIN)
    const QStringList args = QStringList{
        QStringLiteral("/select,") + QDir::toNativeSeparators(info.absoluteFilePath())
    };
    QProcess::startDetached(QStringLiteral("explorer.exe"), args);
#elif defined(Q_OS_MAC)
    // Finder reveal: selects the file without launching it.
    QProcess::startDetached(QStringLiteral("open"), QStringList{ QStringLiteral("-R"),
                                                                 info.absoluteFilePath() });
#else
    // Linux: open the parent directory (xdg-open picks Nautilus/Dolphin/etc.).
    QDesktopServices::openUrl(QUrl::fromLocalFile(info.absolutePath()));
#endif
}

void OSPaths::openDefaultBrowserSettings()
{
#if defined(Q_OS_WIN)
    QDesktopServices::openUrl(QUrl(QStringLiteral("ms-settings:defaultapps")));
#elif defined(Q_OS_MAC)
    QDesktopServices::openUrl(QUrl(QStringLiteral("x-apple.systempreferences:com.apple.preference.general")));
#elif defined(Q_OS_LINUX)
    // xdg-settings has no "open the settings UI" verb, so dispatch on the
    // desktop environment and fall back to the two most common control centers.
    const QByteArray de = qgetenv("XDG_CURRENT_DESKTOP");
    if (de.contains("KDE"))
        QProcess::startDetached(QStringLiteral("systemsettings"), QStringList{ QStringLiteral("kcm_componentchooser") });
    else if (de.contains("XFCE"))
        QProcess::startDetached(QStringLiteral("xfce4-settings-manager"));
    else if (de.contains("GNOME") || de.contains("CINNAMON"))
        QProcess::startDetached(QStringLiteral("gnome-control-center"), QStringList{ QStringLiteral("default-apps") });
    else if (!QProcess::startDetached(QStringLiteral("gnome-control-center"), QStringList{ QStringLiteral("default-apps") }))
        QProcess::startDetached(QStringLiteral("systemsettings"), QStringList{ QStringLiteral("kcm_componentchooser") });
#else
    QDesktopServices::openUrl(QUrl(QStringLiteral("ms-settings:defaultapps")));
#endif
}

bool OSPaths::writeFileAtomic(const QString &filePath, const QByteArray &data,
                              QFileDevice::Permissions permissions)
{
    const QFileInfo info(filePath);
    if (!QDir().mkpath(info.absolutePath()))
        return false;

#if defined(Q_OS_WIN)
    // QSaveFile owns the platform-specific temp-file close/rename sequence.
    // In particular, it avoids the CRT-descriptor/Win32-HANDLE mismatch and
    // sharing violations caused by renaming a QTemporaryFile directly.
    QSaveFile file(filePath);
    if (permissions)
        file.setPermissions(permissions);
    if (!file.open(QIODevice::WriteOnly)) {
        qWarning() << "Failed to open temporary file for" << filePath << file.errorString();
        return false;
    }
    if (file.write(data) != data.size() || !file.flush()) {
        qWarning() << "Failed to write temporary file for" << filePath << file.errorString();
        file.cancelWriting();
        return false;
    }
    if (!file.commit()) {
        qWarning() << "Failed to replace file atomically" << filePath << file.errorString();
        return false;
    }
    return true;
#else
    // The temp file must be unique AND exclusive. QTemporaryFile opens with
    // O_EXCL, preventing a planted symlink from redirecting the write.
    QTemporaryFile tmp(info.absolutePath() + QLatin1Char('/')
                       + info.fileName() + QStringLiteral(".XXXXXX"));
    tmp.setAutoRemove(false);
    if (!tmp.open())
        return false;

    const QString tmpPath = tmp.fileName();
    if (tmp.write(data) != data.size() || !tmp.flush()) {
        tmp.close();
        QFile::remove(tmpPath);
        return false;
    }
    if (permissions && !tmp.setPermissions(permissions)) {
        tmp.close();
        QFile::remove(tmpPath);
        return false;
    }
    if (fsync(tmp.handle()) != 0) {
        tmp.close();
        QFile::remove(tmpPath);
        return false;
    }
    tmp.close();
    if (::rename(tmpPath.toUtf8().constData(), filePath.toUtf8().constData()) != 0) {
        QFile::remove(tmpPath);
        return false;
    }

    // Best-effort: persist the rename itself so a crash cannot resurrect the
    // old file after the new contents were flushed.
    const int dirFd = ::open(info.absolutePath().toUtf8().constData(), O_RDONLY);
    if (dirFd >= 0) {
        (void)::fsync(dirFd);
        ::close(dirFd);
    }
    return true;
#endif
}
