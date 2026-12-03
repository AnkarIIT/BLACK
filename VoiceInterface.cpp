#include "VoiceInterface.h"

VoiceInterface::VoiceInterface(QObject *parent)
    : QObject(parent)
{
}

VoiceInterface::~VoiceInterface() = default;

bool VoiceInterface::isAvailable() const
{
    // Speech recognition backend not bundled; report false but keep API functional.
    return false;
}

void VoiceInterface::startListening()
{
    if (!isAvailable())
        return;
    if (m_listening)
        return;
    m_listening = true;
    emit listeningChanged(true);
}

void VoiceInterface::stopListening()
{
    if (!m_listening)
        return;
    m_listening = false;
    emit listeningChanged(false);
}

bool VoiceInterface::isListening() const
{
    return m_listening;
}
