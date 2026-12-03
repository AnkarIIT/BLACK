#ifndef PERFORMANCEMANAGER_H
#define PERFORMANCEMANAGER_H

#include <QObject>
#include <QString>

class QWebEngineProfile;

// Performance manager. Applies basic optimization hints and tracks profiling state.
class PerformanceManager : public QObject
{
    Q_OBJECT

public:
    enum class OptimizationLevel {
        None,
        Balanced,
        Aggressive,
        BatterySaver
    };
    Q_ENUM(OptimizationLevel)

    explicit PerformanceManager(QObject *parent = nullptr);
    ~PerformanceManager() override;

    void setOptimizationLevel(OptimizationLevel level);
    OptimizationLevel optimizationLevel() const;
    void setWebEngineProfile(QWebEngineProfile *profile);
    void startProfiling();
    void stopProfiling();
    bool isProfiling() const;

private:
    OptimizationLevel m_level = OptimizationLevel::None;
    QWebEngineProfile *m_profile = nullptr;
    bool m_profiling = false;
};

#endif // PERFORMANCEMANAGER_H
