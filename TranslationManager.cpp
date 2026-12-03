#include "TranslationManager.h"

#include <QUrl>
#include <QUrlQuery>
#include <QWebEngineView>

TranslationManager::TranslationManager(QObject *parent)
    : QObject(parent)
{
}

TranslationManager::~TranslationManager() = default;

void TranslationManager::translatePage(QWebEngineView *view, const QString &targetLanguage)
{
    if (!view)
        return;
    const QString lang = targetLanguage.isEmpty() ? m_targetLanguage : targetLanguage;
    const QUrl current = view->url();
    if (!current.isValid() || current.scheme().startsWith(QLatin1String("qrc"))
        || current.scheme().startsWith(QLatin1String("about"))
        || current.scheme().startsWith(QLatin1String("data"))
        || current.scheme().startsWith(QLatin1String("black"))) {
        return;
    }

    // If already on translate.google.com, update target lang.
    if (current.host().contains(QLatin1String("translate.google"))) {
        QUrlQuery q(current);
        q.removeQueryItem(QStringLiteral("tl"));
        q.addQueryItem(QStringLiteral("tl"), lang);
        QUrl updated = current;
        updated.setQuery(q);
        view->setUrl(updated);
        return;
    }

    QUrl translateUrl(QStringLiteral("https://translate.google.com/translate"));
    QUrlQuery query;
    query.addQueryItem(QStringLiteral("sl"), QStringLiteral("auto"));
    query.addQueryItem(QStringLiteral("tl"), lang);
    query.addQueryItem(QStringLiteral("u"), current.toString(QUrl::FullyEncoded));
    translateUrl.setQuery(query);
    view->setUrl(translateUrl);
}

QStringList TranslationManager::availableLanguages() const
{
    return {
        QStringLiteral("en"), QStringLiteral("es"), QStringLiteral("fr"), QStringLiteral("de"),
        QStringLiteral("it"), QStringLiteral("pt"), QStringLiteral("ru"), QStringLiteral("zh-CN"),
        QStringLiteral("zh-TW"), QStringLiteral("ja"), QStringLiteral("ko"), QStringLiteral("ar"),
        QStringLiteral("hi"), QStringLiteral("bn"), QStringLiteral("ur"), QStringLiteral("tr"),
        QStringLiteral("nl"), QStringLiteral("pl"), QStringLiteral("sv"), QStringLiteral("vi"),
        QStringLiteral("th"), QStringLiteral("id"), QStringLiteral("ms"), QStringLiteral("uk")
    };
}

QString TranslationManager::targetLanguage() const
{
    return m_targetLanguage;
}

bool TranslationManager::setTargetLanguage(const QString &code)
{
    const QString c = code.trimmed();
    if (c.isEmpty())
        return false;
    m_targetLanguage = c;
    return true;
}
