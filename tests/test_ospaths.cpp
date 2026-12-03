#include <QtTest>
#include <QTemporaryDir>
#include <QFile>

#include "../OSPaths.h"

class TestOSPaths : public QObject
{
    Q_OBJECT

private slots:
    void atomicWriteReplacesContents()
    {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString path = dir.filePath(QStringLiteral("store.json"));

        QVERIFY(OSPaths::writeFileAtomic(path, QByteArrayLiteral("first"),
                                         QFile::ReadOwner | QFile::WriteOwner));
        QVERIFY(OSPaths::writeFileAtomic(path, QByteArrayLiteral("second"),
                                         QFile::ReadOwner | QFile::WriteOwner));

        QFile file(path);
        QVERIFY(file.open(QIODevice::ReadOnly));
        QCOMPARE(file.readAll(), QByteArrayLiteral("second"));
    }
};

QTEST_APPLESS_MAIN(TestOSPaths)
#include "test_ospaths.moc"
