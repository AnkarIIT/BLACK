#ifndef SANDBOX_H
#define SANDBOX_H

#include <QString>

// Reports Chromium/QtWebEngine sandbox status. QtWebEngine manages the
// Chromium sandbox; this class reflects platform support and status.
class SandboxManager
{
public:
    SandboxManager();

    static bool isSupported();
    bool enable();
    QString sandboxStatus() const;

private:
    bool m_enabled = false;
};

#endif // SANDBOX_H
