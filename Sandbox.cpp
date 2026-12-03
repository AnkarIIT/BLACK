#include "Sandbox.h"

#include <QSysInfo>

SandboxManager::SandboxManager() = default;

bool SandboxManager::isSupported()
{
#if defined(Q_OS_WIN) || defined(Q_OS_LINUX) || defined(Q_OS_MACOS)
    return true;
#else
    return false;
#endif
}

bool SandboxManager::enable()
{
    m_enabled = isSupported();
    return m_enabled;
}

QString SandboxManager::sandboxStatus() const
{
    if (m_enabled)
        return QStringLiteral("enabled (managed by QtWebEngine/Chromium)");
    if (isSupported())
        return QStringLiteral("available (managed by QtWebEngine/Chromium)");
    return QStringLiteral("not supported on this platform");
}
