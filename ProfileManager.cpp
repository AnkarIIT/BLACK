#include "ProfileManager.h"

#include <QDir>
#include <QRegularExpression>
#include <QStandardPaths>
#include <QUuid>
#include <QVariantMap>

ProfileManager::ProfileManager()
    : QObject(nullptr)
{
    ensureDefault();
}

ProfileManager::~ProfileManager() = default;

ProfileManager &ProfileManager::instance()
{
    static ProfileManager s_instance;
    return s_instance;
}

void ProfileManager::ensureDefault()
{
    if (!m_profiles.isEmpty())
        return;
    ProfileInfo def;
    def.id = QStringLiteral("default");
    def.name = QStringLiteral("Default");
    m_profiles.append(def);
    m_current = def;
}

QString ProfileManager::profileStorageName(const QString &id) const
{
    if (id == QLatin1String("default"))
        return QString();
    QString safe = id;
    safe.replace(QRegularExpression(QStringLiteral("[^a-zA-Z0-9_-]")), QStringLiteral("_"));
    return QStringLiteral("profile-") + safe;
}

QWebEngineProfile *ProfileManager::webEngineProfile(const QString &profileId) const
{
    const QString id = profileId.isEmpty() ? m_current.id : profileId;
    if (id == QLatin1String("default"))
        return QWebEngineProfile::defaultProfile();

    auto it = m_engineProfiles.find(id);
    if (it != m_engineProfiles.end() && it.value())
        return it.value();

    const QString storageName = profileStorageName(id);
    auto *profile = new QWebEngineProfile(storageName, const_cast<ProfileManager *>(this));
    const QString base = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + QStringLiteral("/profiles/") + storageName;
    QDir().mkpath(base);
    profile->setCachePath(base + QStringLiteral("/cache"));
    profile->setPersistentStoragePath(base + QStringLiteral("/storage"));
    profile->setPersistentCookiesPolicy(QWebEngineProfile::AllowPersistentCookies);
    m_engineProfiles.insert(id, profile);
    return profile;
}

ProfileInfo ProfileManager::currentProfile() const
{
    return m_current;
}

QStringList ProfileManager::availableProfiles() const
{
    QStringList ids;
    ids.reserve(m_profiles.size());
    for (const ProfileInfo &p : m_profiles)
        ids.append(p.id);
    return ids;
}

QString ProfileManager::currentProfileId() const
{
    return m_current.id;
}

QVariantList ProfileManager::getProfiles() const
{
    QVariantList list;
    for (const ProfileInfo &p : m_profiles) {
        QVariantMap entry;
        entry.insert(QStringLiteral("id"), p.id);
        entry.insert(QStringLiteral("name"), p.name);
        entry.insert(QStringLiteral("isDefault"), p.id == QLatin1String("default"));
        list.append(entry);
    }
    return list;
}

bool ProfileManager::renameProfile(const QString &id, const QString &name)
{
    const QString trimmed = name.trimmed();
    if (trimmed.isEmpty())
        return false;
    for (ProfileInfo &p : m_profiles) {
        if (p.id == id) {
            p.name = trimmed;
            if (m_current.id == id)
                m_current.name = trimmed;
            emit changed();
            return true;
        }
    }
    return false;
}

bool ProfileManager::deleteProfile(const QString &id)
{
    if (id.isEmpty() || id == QLatin1String("default"))
        return false;
    for (int i = 0; i < m_profiles.size(); ++i) {
        if (m_profiles.at(i).id == id) {
            m_profiles.removeAt(i);
            if (m_engineProfiles.contains(id)) {
                QWebEngineProfile *p = m_engineProfiles.take(id);
                if (p && p != QWebEngineProfile::defaultProfile())
                    p->deleteLater();
            }
            if (m_current.id == id) {
                m_current = m_profiles.first();
                emit changed();
            }
            return true;
        }
    }
    return false;
}

bool ProfileManager::createProfile(const QString &name)
{
    const QString trimmed = name.trimmed();
    if (trimmed.isEmpty())
        return false;
    ProfileInfo p;
    p.id = QUuid::createUuid().toString(QUuid::Id128);
    p.name = trimmed;
    m_profiles.append(p);
    emit changed();
    return true;
}

bool ProfileManager::switchProfile(const QString &id)
{
    for (const ProfileInfo &p : m_profiles) {
        if (p.id == id) {
            if (m_current.id == id)
                return true;
            m_current = p;
            emit changed();
            return true;
        }
    }
    return false;
}
