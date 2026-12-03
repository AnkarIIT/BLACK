#ifndef I18NMANAGER_H
#define I18NMANAGER_H

#include <QObject>
#include <QString>
#include <QStringList>

// Internationalisation manager. Loads .qm translation catalogs from
// :/i18n or the application translations directory when available.
class I18nManager : public QObject
{
    Q_OBJECT

public:
    static I18nManager &instance();
    explicit I18nManager(QObject *parent = nullptr);
    ~I18nManager() override;

    void initialize();
    Q_INVOKABLE QString currentLanguage() const;
    Q_INVOKABLE bool setLanguage(const QString &code);
    Q_INVOKABLE QStringList availableLanguages() const;

private:
    QString m_current = QStringLiteral("en");
    class QTranslator *m_translator = nullptr;
    class QTranslator *m_qtTranslator = nullptr;
};

#endif // I18NMANAGER_H
