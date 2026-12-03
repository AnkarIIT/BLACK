#include "SyncManager.h"

#include <QDateTime>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>

#include "ShelfStore.h"

SyncManager::SyncManager(QObject *parent)
    : QObject(parent)
{
}

SyncManager::~SyncManager() = default;

void SyncManager::initialize(QObject *webChannelOwner,
                             PasswordStore *passwords,
                             ShelfStore *bookmarks,
                             ShelfStore *history,
                             BrowserSettings *settings,
                             ExtensionManager *extensions,
                             Account *account)
{
    m_webChannelOwner = webChannelOwner;
    m_passwords = passwords;
    m_bookmarks = bookmarks;
    m_history = history;
    m_settings = settings;
    m_extensions = extensions;
    m_account = account;
}

bool SyncManager::isEnabled() const
{
    return m_enabled;
}

bool SyncManager::isSyncing() const
{
    return m_syncing;
}

void SyncManager::setEnabled(bool enabled)
{
    if (m_enabled == enabled)
        return;
    m_enabled = enabled;
    emit syncStateChanged();
}

bool SyncManager::exportToFile(const QString &path)
{
    if (path.isEmpty())
        return false;
    m_syncing = true;
    emit syncStateChanged();
    QJsonObject root;
    root[QStringLiteral("version")] = 1;
    root[QStringLiteral("exportedAt")] = QDateTime::currentDateTimeUtc().toString(Qt::ISODate);
    if (m_bookmarks)
        root[QStringLiteral("bookmarks")] = QJsonDocument::fromJson(m_bookmarks->json().toUtf8()).array();
    if (m_history)
        root[QStringLiteral("history")] = QJsonDocument::fromJson(m_history->json().toUtf8()).array();
    QFile f(path);
    bool ok = f.open(QIODevice::WriteOnly | QIODevice::Truncate);
    if (ok) {
        f.write(QJsonDocument(root).toJson(QJsonDocument::Indented));
        f.close();
    }
    m_syncing = false;
    emit syncStateChanged();
    return ok;
}

bool SyncManager::importFromFile(const QString &path)
{
    if (path.isEmpty())
        return false;
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly))
        return false;
    const QJsonDocument doc = QJsonDocument::fromJson(f.readAll());
    f.close();
    if (!doc.isObject())
        return false;
    m_syncing = true;
    emit syncStateChanged();
    const QJsonObject root = doc.object();
    if (m_bookmarks && root.value(QStringLiteral("bookmarks")).isArray())
        m_bookmarks->importBookmarks(root.value(QStringLiteral("bookmarks")).toArray());
    if (m_history && root.value(QStringLiteral("history")).isArray())
        m_history->importBookmarks(root.value(QStringLiteral("history")).toArray());
    m_syncing = false;
    emit syncStateChanged();
    return true;
}
