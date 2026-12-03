#ifndef REWARDSMANAGER_H
#define REWARDSMANAGER_H

#include <QObject>
#include <QString>

// Rewards manager. Local opt-in rewards state.
class RewardsManager : public QObject
{
    Q_OBJECT

public:
    explicit RewardsManager(QObject *parent = nullptr);
    ~RewardsManager() override;

    Q_INVOKABLE QString displayName() const;
    Q_INVOKABLE bool isEnabled() const;
    Q_INVOKABLE void setEnabled(bool enabled);

private:
    bool m_enabled = false;
};

#endif // REWARDSMANAGER_H
