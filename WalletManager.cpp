#include "WalletManager.h"

#include <QWebChannel>

WalletManager::WalletManager(QObject *parent)
    : QObject(parent)
{
}

WalletManager::~WalletManager() = default;

void WalletManager::registerWeb3Provider(QWebChannel *channel)
{
    m_channel = channel;
    // No external wallet backend bundled; keep channel reference for future wiring.
}

bool WalletManager::isAvailable() const
{
    return false;
}
