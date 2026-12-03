#ifndef AIMANAGER_H
#define AIMANAGER_H

#include <QObject>
#include <QString>

// AI provider configuration manager. Stores provider/model configuration.
// Actual inference requires an external provider configured by the user.
class AIManager : public QObject
{
    Q_OBJECT

public:
    enum class Provider {
        Ollama,
        OpenAI,
        Anthropic,
        Local,
        None
    };
    Q_ENUM(Provider)

    explicit AIManager(QObject *parent = nullptr);
    ~AIManager() override;

    void setProvider(Provider provider);
    Provider provider() const;
    Q_INVOKABLE bool isAvailable() const;
    void setEndpoint(const QString &endpoint);
    QString endpoint() const;
    void setModel(const QString &model);
    QString model() const;

private:
    Provider m_provider = Provider::None;
    QString m_endpoint;
    QString m_model;
};

#endif // AIMANAGER_H
