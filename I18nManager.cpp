#include "I18nManager.h"

#include <QCoreApplication>
#include <QDir>
#include <QLibraryInfo>
#include <QLocale>
#include <QTranslator>

I18nManager::I18nManager(QObject *parent)
    : QObject(parent)
{
}

I18nManager::~I18nManager() = default;

I18nManager &I18nManager::instance()
{
    static I18nManager s_instance;
    return s_instance;
}

void I18nManager::initialize()
{
    if (m_current.isEmpty())
        m_current = QLocale::system().name();
    setLanguage(m_current);
}

QString I18nManager::currentLanguage() const
{
    return m_current;
}

bool I18nManager::setLanguage(const QString &code)
{
    const QString c = code.trimmed();
    if (c.isEmpty())
        return false;

    if (m_translator) {
        QCoreApplication::removeTranslator(m_translator);
        m_translator->deleteLater();
        m_translator = nullptr;
    }
    if (m_qtTranslator) {
        QCoreApplication::removeTranslator(m_qtTranslator);
        m_qtTranslator->deleteLater();
        m_qtTranslator = nullptr;
    }

    m_current = c;
    if (c.startsWith(QLatin1String("en"), Qt::CaseInsensitive))
        return true;

    m_translator = new QTranslator(this);
    const QString qmName = QStringLiteral("black_") + c;
    const QStringList dirs = {
        QCoreApplication::applicationDirPath() + QStringLiteral("/i18n"),
        QCoreApplication::applicationDirPath() + QStringLiteral("/translations"),
        QStringLiteral(":/i18n"),
        QStringLiteral(":/translations")
    };
    bool loaded = false;
    for (const QString &dir : dirs) {
        if (m_translator->load(qmName, dir)) {
            QCoreApplication::installTranslator(m_translator);
            loaded = true;
            break;
        }
    }
    if (!loaded) {
        m_translator->deleteLater();
        m_translator = nullptr;
    }

    m_qtTranslator = new QTranslator(this);
    const QString qtBase = QStringLiteral("qtbase_") + QLocale(c).name();
    if (m_qtTranslator->load(qtBase, QLibraryInfo::path(QLibraryInfo::TranslationsPath)))
        QCoreApplication::installTranslator(m_qtTranslator);
    else {
        m_qtTranslator->deleteLater();
        m_qtTranslator = nullptr;
    }

    return true;
}

QStringList I18nManager::availableLanguages() const
{
    QStringList langs = { QStringLiteral("en") };
    const QStringList dirs = {
        QCoreApplication::applicationDirPath() + QStringLiteral("/i18n"),
        QCoreApplication::applicationDirPath() + QStringLiteral("/translations"),
        QStringLiteral(":/i18n"),
        QStringLiteral(":/translations")
    };
    for (const QString &dir : dirs) {
        const QDir d(dir);
        for (const QString &f : d.entryList({QStringLiteral("black_*.qm")}, QDir::Files)) {
            QString code = f.mid(6);
            if (code.endsWith(QStringLiteral(".qm")))
                code.chop(3);
            if (!code.isEmpty() && !langs.contains(code))
                langs.append(code);
        }
    }
    return langs;
}
