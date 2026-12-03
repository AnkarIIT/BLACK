#include "RewardsManager.h"

RewardsManager::RewardsManager(QObject *parent)
    : QObject(parent)
{
}

RewardsManager::~RewardsManager() = default;

QString RewardsManager::displayName() const
{
    return m_enabled ? QStringLiteral("BLACK Rewards") : QString();
}

bool RewardsManager::isEnabled() const
{
    return m_enabled;
}

void RewardsManager::setEnabled(bool enabled)
{
    m_enabled = enabled;
}
