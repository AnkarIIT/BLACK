#ifndef CRASHREPORTER_H
#define CRASHREPORTER_H

#include <QObject>
#include <QHash>
#include <QString>

// Lightweight local crash reporter. Writes crash/diagnostic reports to disk
// in the app data directory. No external upload is performed.
class CrashReporter : public QObject
{
    Q_OBJECT

public:
    static CrashReporter &instance();

    bool initialize();
    void setUserConsent(bool consent);
    void setEnabled(bool enabled);
    void setAnnotation(const QString &key, const QString &value);
    void logCrash(const QString &reason);

    bool isEnabled() const;
    bool userConsent() const;
    QString annotation(const QString &key) const;
    QString crashReportDir() const;

private:
    CrashReporter();
    ~CrashReporter() override;

    Q_DISABLE_COPY(CrashReporter)

    bool m_initialized = false;
    bool m_userConsent = false;
    bool m_enabled = false;
    QHash<QString, QString> m_annotations;
    QString m_reportDir;
};

#endif // CRASHREPORTER_H
