#ifndef PROFILEMANAGER_H
#define PROFILEMANAGER_H

#include <QObject>
#include <QString>
#include <QStringList>
#include <QList>
#include <QHash>
#include <QVariantList>

#include <QWebEngineProfile>

struct ProfileInfo
{
    QString id;
    QString name;
};

// Multi-profile manager. Supports creating, renaming, deleting and switching
// between named QWebEngineProfiles.
class ProfileManager : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString currentProfileId READ currentProfileId NOTIFY changed)

public:
    static ProfileManager &instance();

    QWebEngineProfile *webEngineProfile(const QString &profileId) const;
    ProfileInfo currentProfile() const;
    Q_INVOKABLE QStringList availableProfiles() const;
    QString currentProfileId() const;
    Q_INVOKABLE QVariantList getProfiles() const;
    Q_INVOKABLE bool renameProfile(const QString &id, const QString &name);
    Q_INVOKABLE bool deleteProfile(const QString &id);
    Q_INVOKABLE bool createProfile(const QString &name);
    Q_INVOKABLE bool switchProfile(const QString &id);

signals:
    void changed();

private:
    ProfileManager();
    ~ProfileManager() override;
    Q_DISABLE_COPY(ProfileManager)

    QString profileStorageName(const QString &id) const;
    void ensureDefault();

    ProfileInfo m_current;
    QList<ProfileInfo> m_profiles;
    mutable QHash<QString, QWebEngineProfile *> m_engineProfiles;
};

#endif // PROFILEMANAGER_H
