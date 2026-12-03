#ifndef READERMODE_H
#define READERMODE_H

#include <QObject>
#include <QSet>
#include <QString>
#include <QUrl>

class QWebEngineView;

// The subset of article metadata a readability extractor would produce.
// Populated by extract(); in this build no extraction ever runs, so a caller
// that builds one by hand (tests do) is the only source of these values.
struct ArticleContent
{
    QString title;
    QString byline;
    QString content;
    QString textContent;
    QString excerpt;
    QString dir;        // "ltr" or "rtl"
    QString siteName;
    QUrl url;
    QString date;
    QString author;
    int length = 0;    // Estimated word count.
};

// Reader mode: extracts article content from the current page via injected JS
// and renders a clean, readable HTML view. Presentation settings (font size,
// dark mode, font family, line height) are applied to the rendered document.
class ReaderMode : public QObject
{
    Q_OBJECT

public:
    explicit ReaderMode(QObject *parent = nullptr);
    ~ReaderMode() override;

    bool isInReaderMode(QWebEngineView *view) const;
    void toggleReaderMode(QWebEngineView *view);
    Q_INVOKABLE bool extract(QWebEngineView *view);

    // Renders the reader stylesheet for the given theme.
    static QString readerModeStylesheet(bool dark);

    // Renders a complete HTML document around an already populated ArticleContent.
    static QString readerModeTemplate(const ArticleContent &article, bool dark);

    // Same as readerModeTemplate() using this instance's presentation settings.
    QString buildReaderModeHTML(const ArticleContent &article) const;

    int fontSize() const;          // 12..32, default 18
    void setFontSize(int size);    // Clamped to 12..32.

    bool darkMode() const;
    void setDarkMode(bool dark);

    QString fontFamily() const;    // Default "Georgia, serif"
    void setFontFamily(const QString &family);

    double lineHeight() const;     // 1.2..2.5, default 1.6
    void setLineHeight(double height); // Clamped to 1.2..2.5.

signals:
    void extractionFailed(const QString &error);
    void readerModeToggled(bool enabled);
    void articleExtracted(const QString &title, const QString &html);

private:
    void enterReaderMode(QWebEngineView *view);
    void exitReaderMode(QWebEngineView *view);
    static QString extractionScript();

    QHash<QWebEngineView *, QUrl> m_originalUrls;
    QSet<QWebEngineView *> m_activeViews;

    int m_fontSize = 18;
    bool m_darkMode = false;
    QString m_fontFamily = QStringLiteral("Georgia, serif");
    double m_lineHeight = 1.6;
};

#endif // READERMODE_H
