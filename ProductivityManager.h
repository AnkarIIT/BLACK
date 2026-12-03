#ifndef PRODUCTIVITYMANAGER_H
#define PRODUCTIVITYMANAGER_H

#include <QObject>

// Productivity manager. Provides focus mode state for the UI.
class ProductivityManager : public QObject
{
    Q_OBJECT

public:
    explicit ProductivityManager(QObject *parent = nullptr);
    ~ProductivityManager() override;

    Q_INVOKABLE bool isFocusModeEnabled() const;
    Q_INVOKABLE bool setFocusModeEnabled(bool enabled);

signals:
    void focusModeChanged(bool enabled);

private:
    bool m_focusMode = false;
};

#endif // PRODUCTIVITYMANAGER_H
