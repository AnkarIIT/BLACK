#include "WebRTCManager.h"

WebRTCManager::WebRTCManager(QObject *parent)
    : QObject(parent)
{
    m_iceServers = { QStringLiteral("stun:stun.l.google.com:19302") };
}

WebRTCManager::~WebRTCManager() = default;

void WebRTCManager::setSignalingServer(const QString &url)
{
    m_signalingServer = url.trimmed();
}

QString WebRTCManager::signalingServer() const
{
    return m_signalingServer;
}

void WebRTCManager::setIceServers(const QStringList &servers)
{
    m_iceServers = servers;
}

QStringList WebRTCManager::iceServers() const
{
    return m_iceServers;
}
