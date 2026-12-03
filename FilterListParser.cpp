#include "FilterListParser.h"

#include <QFile>
#include <QTextStream>

FilterListParser::FilterListParser(QObject *parent)
    : QObject(parent)
{
}

FilterListParser::~FilterListParser() = default;

static bool matchRule(const FilterListParser & /*unused*/, const QString &urlStr, const QString &host, const QString &pattern, bool domainAnchor, bool startsWith)
{
    if (domainAnchor) {
        // ||example.com^  -> host contains domain
        QString p = pattern;
        if (p.endsWith(QLatin1Char('^')))
            p.chop(1);
        if (host == p || host.endsWith(QLatin1Char('.') + p))
            return true;
        return urlStr.contains(p);
    }
    if (startsWith)
        return urlStr.startsWith(pattern);
    return urlStr.contains(pattern);
}

bool FilterListParser::matches(const QUrl &url, const QString &documentDomain, const QString &resourceType) const
{
    Q_UNUSED(documentDomain)
    Q_UNUSED(resourceType)
    const QString urlStr = url.toString();
    const QString host = url.host().toLower();
    bool blocked = false;
    for (const Rule &r : m_rules) {
        if (matchRule(*this, urlStr, host, r.pattern, r.domainAnchor, r.startsWith)) {
            blocked = r.blocking;
        }
    }
    return blocked;
}

int FilterListParser::ruleCount() const
{
    return m_rules.size();
}

bool FilterListParser::loadFromString(const QString &content)
{
    QList<Rule> parsed;
    const QStringList lines = content.split(QLatin1Char('\n'));
    for (QString line : lines) {
        line = line.trimmed();
        if (line.isEmpty() || line.startsWith(QLatin1Char('!')) || line.startsWith(QLatin1Char('[')))
            continue;
        if (line.contains(QLatin1Char('#')) && !line.contains(QStringLiteral("://")))
            continue; // skip cosmetic rules for now

        Rule r;
        if (line.startsWith(QStringLiteral("@@"))) {
            r.blocking = false;
            line = line.mid(2);
        }
        if (line.startsWith(QStringLiteral("||"))) {
            r.domainAnchor = true;
            line = line.mid(2);
        } else if (line.startsWith(QLatin1Char('|'))) {
            r.startsWith = true;
            line = line.mid(1);
        }
        // strip options for simple matching
        const int dollar = line.indexOf(QLatin1Char('$'));
        if (dollar >= 0)
            line = line.left(dollar);
        if (line.endsWith(QLatin1Char('^')))
            line.chop(1);
        r.pattern = line.toLower();
        if (r.pattern.isEmpty())
            continue;
        parsed.append(r);
    }
    m_rules = parsed;
    return true;
}

bool FilterListParser::loadFromFile(const QString &path)
{
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text))
        return false;
    return loadFromString(QString::fromUtf8(f.readAll()));
}

bool FilterListParser::reload()
{
    // No remote list configured; keep existing rules. Return true if we have rules.
    return !m_rules.isEmpty();
}

FilterListUpdater::FilterListUpdater(FilterListParser *parser, QObject *parent)
    : QObject(parent)
    , m_parser(parser)
{
}

FilterListUpdater::~FilterListUpdater() = default;

void FilterListUpdater::start()
{
    m_running = true;
}

void FilterListUpdater::stop()
{
    m_running = false;
}
