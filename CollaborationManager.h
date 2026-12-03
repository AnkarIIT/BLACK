#ifndef COLLABORATIONMANAGER_H
#define COLLABORATIONMANAGER_H

#include <QObject>

class WebRTCManager;
class SyncManager;

// Collaboration manager. Tracks collaboration dependencies; real-time
// collaboration requires signaling/sync backends.
class CollaborationManager : public QObject
{
    Q_OBJECT

public:
    explicit CollaborationManager(QObject *parent = nullptr);
    ~CollaborationManager() override;

    Q_INVOKABLE bool isSupported() const;
    void setWebRTCManager(WebRTCManager *manager);
    void setSyncManager(SyncManager *manager);

private:
    WebRTCManager *m_webRTC = nullptr;
    SyncManager *m_sync = nullptr;
};

#endif // COLLABORATIONMANAGER_H
