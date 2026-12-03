#include "PerformanceManager.h"

#include <QWebEngineProfile>
#include <QWebEngineSettings>

PerformanceManager::PerformanceManager(QObject *parent)
    : QObject(parent)
{
}

PerformanceManager::~PerformanceManager() = default;

void PerformanceManager::setOptimizationLevel(OptimizationLevel level)
{
    m_level = level;
    if (!m_profile)
        return;
    auto *s = m_profile->settings();
    if (!s)
        return;
    // Apply conservative, safe hints.
    const bool aggressive = (level == OptimizationLevel::Aggressive || level == OptimizationLevel::BatterySaver);
    s->setAttribute(QWebEngineSettings::PlaybackRequiresUserGesture, aggressive);
    s->setAttribute(QWebEngineSettings::ScrollAnimatorEnabled, !aggressive);
}

PerformanceManager::OptimizationLevel PerformanceManager::optimizationLevel() const
{
    return m_level;
}

void PerformanceManager::setWebEngineProfile(QWebEngineProfile *profile)
{
    m_profile = profile;
    setOptimizationLevel(m_level);
}

void PerformanceManager::startProfiling()
{
    m_profiling = true;
}

void PerformanceManager::stopProfiling()
{
    m_profiling = false;
}

bool PerformanceManager::isProfiling() const
{
    return m_profiling;
}
