#include "CollaborationManager.h"

CollaborationManager::CollaborationManager(QObject *parent)
    : QObject(parent)
{
}

CollaborationManager::~CollaborationManager() = default;

bool CollaborationManager::isSupported() const
{
    return m_webRTC != nullptr && m_sync != nullptr;
}

void CollaborationManager::setWebRTCManager(WebRTCManager *manager)
{
    m_webRTC = manager;
}

void CollaborationManager::setSyncManager(SyncManager *manager)
{
    m_sync = manager;
}
