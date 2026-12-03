#ifndef AIAGENTMANAGER_H
#define AIAGENTMANAGER_H

#include <QObject>

// AI agent manager. Tracks agent configuration; execution requires a
// configured AI provider backend.
class AIAgentManager : public QObject
{
    Q_OBJECT

public:
    explicit AIAgentManager(QObject *parent = nullptr);
    ~AIAgentManager() override;

    Q_INVOKABLE bool isEnabled() const;
    Q_INVOKABLE void setEnabled(bool enabled);

private:
    bool m_enabled = false;
};

#endif // AIAGENTMANAGER_H
