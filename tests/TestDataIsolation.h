#ifndef TESTDATAISOLATION_H
#define TESTDATAISOLATION_H

#include <QDir>
#include <QFileInfo>
#include <QStandardPaths>
#include <QString>

// Use Qt's dedicated test-data root and start each test executable with a
// clean application-specific directory. The qttest guard makes it impossible
// for this helper to remove a production BLACK profile by mistake.
inline bool resetTestDataDirectory()
{
    QStandardPaths::setTestModeEnabled(true);
    const QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    if (!dir.contains(QStringLiteral("qttest"), Qt::CaseInsensitive))
        return false;
    if (QFileInfo::exists(dir) && !QDir(dir).removeRecursively())
        return false;
    return QDir().mkpath(dir);
}

#endif
