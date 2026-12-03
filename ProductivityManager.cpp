#include "ProductivityManager.h"

ProductivityManager::ProductivityManager(QObject *parent)
    : QObject(parent)
{
}

ProductivityManager::~ProductivityManager() = default;

bool ProductivityManager::isFocusModeEnabled() const
{
    return m_focusMode;
}

bool ProductivityManager::setFocusModeEnabled(bool enabled)
{
    if (m_focusMode == enabled)
        return true;
    m_focusMode = enabled;
    emit focusModeChanged(m_focusMode);
    return true;
}
