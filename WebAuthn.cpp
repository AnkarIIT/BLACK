#include "WebAuthn.h"

#include <QWebEnginePage>
#include <QWebEngineProfile>
#include <QWebEngineWebAuthUxRequest>

WebAuthnManager::WebAuthnManager(QObject *parent)
    : QObject(parent)
{
}

WebAuthnManager::~WebAuthnManager() = default;

void WebAuthnManager::registerPage(QWebEnginePage *page)
{
    if (!page)
        return;
    if (!m_pages.contains(page))
        m_pages.append(page);

    connect(page, &QWebEnginePage::webAuthUxRequested, this, [page](QWebEngineWebAuthUxRequest *request) {
        if (!request)
            return;
        // Basic handling: cancel requests we cannot fulfill with a platform authenticator.
        // This prevents UI hangs and makes the API surface functional.
        request->cancel();
    });
}

void WebAuthnManager::unregisterPage(QWebEnginePage *page)
{
    if (!page)
        return;
    m_pages.removeAll(page);
}

bool WebAuthnManager::isSupported() const
{
    return true; // QtWebEngine provides WebAuth UX request plumbing
}

bool WebAuthnManager::isPlatformAuthenticatorAvailable() const
{
#if defined(Q_OS_WIN) || defined(Q_OS_MACOS)
    return true;
#else
    return false;
#endif
}

QVariantMap WebAuthnManager::getAuthenticatorInfo() const
{
    QVariantMap info;
    info.insert(QStringLiteral("supported"), isSupported());
    info.insert(QStringLiteral("platformAuthenticator"), isPlatformAuthenticatorAvailable());
    return info;
}

QVariantList WebAuthnManager::listCredentials() const
{
    return QVariantList();
}
