#ifndef WALLETMANAGER_H
#define WALLETMANAGER_H

#include <QObject>

class QWebChannel;

// Wallet manager. Provides a minimal Web3 provider bridge placeholder.
// Full EIP-1193 wallet requires a configured wallet backend.
class WalletManager : public QObject
{
    Q_OBJECT

public:
    explicit WalletManager(QObject *parent = nullptr);
    ~WalletManager() override;

    void registerWeb3Provider(QWebChannel *channel);
    Q_INVOKABLE bool isAvailable() const;

private:
    QWebChannel *m_channel = nullptr;
};

#endif // WALLETMANAGER_H
