#ifndef FILTERLISTPARSER_H
#define FILTERLISTPARSER_H

#include <QObject>
#include <QList>
#include <QString>
#include <QUrl>

// Basic adblock-style filter list parser. Supports common EasyList patterns:
// ||domain^, |url, simple substring rules, and exception rules (@@).
class FilterListParser : public QObject
{
    Q_OBJECT

public:
    explicit FilterListParser(QObject *parent = nullptr);
    ~FilterListParser() override;

    bool matches(const QUrl &url, const QString &documentDomain, const QString &resourceType) const;
    int ruleCount() const;
    Q_INVOKABLE bool reload();
    bool loadFromString(const QString &content);
    bool loadFromFile(const QString &path);

private:
    struct Rule
    {
        QString pattern;
        QString domain;
        bool blocking = true;
        bool domainAnchor = false;
        bool startsWith = false;
    };

    QList<Rule> m_rules;
};

class FilterListUpdater : public QObject
{
    Q_OBJECT

public:
    explicit FilterListUpdater(FilterListParser *parser, QObject *parent = nullptr);
    ~FilterListUpdater() override;

    void start();
    void stop();

private:
    FilterListParser *m_parser = nullptr;
    bool m_running = false;
};

#endif // FILTERLISTPARSER_H
