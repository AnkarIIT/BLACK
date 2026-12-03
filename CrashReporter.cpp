#include "CrashReporter.h"

#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QStandardPaths>
#include <QSysInfo>
#include <QTextStream>

CrashReporter::CrashReporter()
    : QObject(nullptr)
{
}

CrashReporter::~CrashReporter() = default;

CrashReporter &CrashReporter::instance()
{
    static CrashReporter s_instance;
    return s_instance;
}

bool CrashReporter::initialize()
{
    const QString base = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    m_reportDir = base + QStringLiteral("/crash-reports");
    QDir().mkpath(m_reportDir);
    m_initialized = !m_reportDir.isEmpty();
    return m_initialized;
}

void CrashReporter::setUserConsent(bool consent)
{
    m_userConsent = consent;
    if (!consent)
        m_enabled = false;
}

void CrashReporter::setEnabled(bool enabled)
{
    m_enabled = enabled && m_userConsent;
}

void CrashReporter::setAnnotation(const QString &key, const QString &value)
{
    if (key.isEmpty())
        return;
    m_annotations.insert(key, value);
}

void CrashReporter::logCrash(const QString &reason)
{
    if (!m_initialized)
        initialize();
    if (m_reportDir.isEmpty())
        return;

    const QString ts = QDateTime::currentDateTimeUtc().toString(QStringLiteral("yyyyMMdd_HHmmss_zzz"));
    const QString path = m_reportDir + QStringLiteral("/crash_") + ts + QStringLiteral(".log");
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Text))
        return;
    QTextStream out(&f);
    out << "BLACK Crash Report\n";
    out << "Time: " << QDateTime::currentDateTimeUtc().toString(Qt::ISODate) << "\n";
    out << "Reason: " << reason << "\n";
    out << "App: " << QCoreApplication::applicationName() << " " << QCoreApplication::applicationVersion() << "\n";
    out << "OS: " << QSysInfo::prettyProductName() << "\n";
    out << "Kernel: " << QSysInfo::kernelType() << " " << QSysInfo::kernelVersion() << "\n";
    out << "Arch: " << QSysInfo::currentCpuArchitecture() << "\n";
    for (auto it = m_annotations.constBegin(); it != m_annotations.constEnd(); ++it)
        out << "Annotation[" << it.key() << "]: " << it.value() << "\n";
}

bool CrashReporter::isEnabled() const
{
    return m_enabled;
}

bool CrashReporter::userConsent() const
{
    return m_userConsent;
}

QString CrashReporter::annotation(const QString &key) const
{
    return m_annotations.value(key);
}

QString CrashReporter::crashReportDir() const
{
    return m_reportDir;
}
