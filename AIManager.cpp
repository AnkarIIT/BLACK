#include "AIManager.h"

AIManager::AIManager(QObject *parent)
    : QObject(parent)
{
}

AIManager::~AIManager() = default;

void AIManager::setProvider(Provider provider)
{
    m_provider = provider;
}

AIManager::Provider AIManager::provider() const
{
    return m_provider;
}

bool AIManager::isAvailable() const
{
    if (m_provider == Provider::None)
        return false;
    if (m_provider == Provider::Ollama)
        return !m_endpoint.isEmpty() || !m_model.isEmpty() || true; // local default possible
    return !m_endpoint.isEmpty() || !m_model.isEmpty();
}

void AIManager::setEndpoint(const QString &endpoint)
{
    m_endpoint = endpoint.trimmed();
}

QString AIManager::endpoint() const
{
    return m_endpoint;
}

void AIManager::setModel(const QString &model)
{
    m_model = model.trimmed();
}

QString AIManager::model() const
{
    return m_model;
}
