#ifndef WEBAUTHN_H
#define WEBAUTHN_H

#include <QObject>
#include <QList>
#include <QVariantMap>
#include <QVariantList>

class QWebEnginePage;
class QWebEngineProfile;

// WebAuthn/FIDO2 manager. Hooks into QtWebEngine WebAuth UX requests
// and provides basic request handling.
class WebAuthnManager : public QObject
{
    Q_OBJECT

public:
    explicit WebAuthnManager(QObject *parent = nullptr);
    ~WebAuthnManager() override;

    void registerPage(QWebEnginePage *page);
    void unregisterPage(QWebEnginePage *page);

    Q_INVOKABLE bool isSupported() const;
    Q_INVOKABLE bool isPlatformAuthenticatorAvailable() const;
    Q_INVOKABLE QVariantMap getAuthenticatorInfo() const;
    Q_INVOKABLE QVariantList listCredentials() const;

private:
    QList<QWebEnginePage *> m_pages;
};

#endif // WEBAUTHN_H
