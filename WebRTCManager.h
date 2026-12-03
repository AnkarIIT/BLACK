#ifndef WEBRTCMANAGER_H
#define WEBRTCMANAGER_H

#include <QObject>
#include <QString>

// WebRTC configuration manager. Stores signaling/ICE server configuration
// and exposes it to the browser.
class WebRTCManager : public QObject
{
    Q_OBJECT

public:
    explicit WebRTCManager(QObject *parent = nullptr);
    ~WebRTCManager() override;

    void setSignalingServer(const QString &url);
    QString signalingServer() const;
    void setIceServers(const QStringList &servers);
    QStringList iceServers() const;

private:
    QString m_signalingServer;
    QStringList m_iceServers;
};

#endif // WEBRTCMANAGER_H
