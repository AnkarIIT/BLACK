#ifndef VOICEINTERFACE_H
#define VOICEINTERFACE_H

#include <QObject>

// Voice interface. Reports availability and tracks listening state.
// Full speech recognition requires platform speech services.
class VoiceInterface : public QObject
{
    Q_OBJECT

public:
    explicit VoiceInterface(QObject *parent = nullptr);
    ~VoiceInterface() override;

    Q_INVOKABLE bool isAvailable() const;
    Q_INVOKABLE void startListening();
    Q_INVOKABLE void stopListening();
    Q_INVOKABLE bool isListening() const;

signals:
    void listeningChanged(bool listening);

private:
    bool m_listening = false;
};

#endif // VOICEINTERFACE_H
