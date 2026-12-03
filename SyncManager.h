#ifndef SYNCMANAGER_H
#define SYNCMANAGER_H

#include <QObject>

class QObject;
class PasswordStore;
class ShelfStore;
class BrowserSettings;
class ExtensionManager;
class Account;
class SyncEngine;

// Sync manager. Provides local export/import of syncable data.
// Remote cloud sync can be added with a backend; this implementation
// keeps data local and functional.
class SyncManager : public QObject
{
    Q_OBJECT

public:
    explicit SyncManager(QObject *parent = nullptr);
    ~SyncManager() override;

    void initialize(QObject *webChannelOwner,
                    PasswordStore *passwords,
                    ShelfStore *bookmarks,
                    ShelfStore *history,
                    BrowserSettings *settings,
                    ExtensionManager *extensions,
                    Account *account);

    Q_INVOKABLE bool isEnabled() const;
    Q_INVOKABLE bool isSyncing() const;
    Q_INVOKABLE bool exportToFile(const QString &path);
    Q_INVOKABLE bool importFromFile(const QString &path);
    void setEnabled(bool enabled);

signals:
    void syncStateChanged();

private:
    QObject *m_webChannelOwner = nullptr;
    PasswordStore *m_passwords = nullptr;
    ShelfStore *m_bookmarks = nullptr;
    ShelfStore *m_history = nullptr;
    BrowserSettings *m_settings = nullptr;
    ExtensionManager *m_extensions = nullptr;
    Account *m_account = nullptr;
    SyncEngine *m_engine = nullptr;
    bool m_enabled = false;
    bool m_syncing = false;
};

#endif // SYNCMANAGER_H
