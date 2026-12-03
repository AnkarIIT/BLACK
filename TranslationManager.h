#ifndef TRANSLATIONMANAGER_H
#define TRANSLATIONMANAGER_H

#include <QObject>
#include <QString>
#include <QStringList>

class QWebEngineView;

// Page translation manager. Uses Google Translate web endpoint to translate
// the current page URL. The target language is configurable.
class TranslationManager : public QObject
{
    Q_OBJECT

public:
    explicit TranslationManager(QObject *parent = nullptr);
    ~TranslationManager() override;

    void translatePage(QWebEngineView *view, const QString &targetLanguage);

    Q_INVOKABLE QStringList availableLanguages() const;
    Q_INVOKABLE QString targetLanguage() const;
    Q_INVOKABLE bool setTargetLanguage(const QString &code);

private:
    QString m_targetLanguage = QStringLiteral("en");
};

#endif // TRANSLATIONMANAGER_H
