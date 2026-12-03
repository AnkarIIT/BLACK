#include <QtTest>
#include <QDateTime>
#include <QLocale>

#include "../History.h"
#include "../ShelfStore.h"

class TestHistoryEntry : public QObject
{
    Q_OBJECT

private slots:
    void normalizedUrlMatchesShelfStore()
    {
        const QString url = QStringLiteral("HTTPS://Example.COM:443/a/../b?x=1#fragment");
        QCOMPARE(HistoryEntry::normalizedUrl(url), ShelfStore::normalizedUrl(url));
    }

    void oldVisitUsesLocaleShortDate()
    {
        HistoryEntry entry;
        entry.visitTime = QDateTime::currentMSecsSinceEpoch() - (8LL * 24 * 60 * 60 * 1000);

        QDateTime visit;
        visit.setMSecsSinceEpoch(entry.visitTime);
        const QString expected = QLocale::system().toString(visit.date(), QLocale::ShortFormat);
        QCOMPARE(entry.timeAgo(), expected);
    }
};

QTEST_APPLESS_MAIN(TestHistoryEntry)
#include "test_history.moc"
