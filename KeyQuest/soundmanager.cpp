/**
 * @file soundmanager.cpp
 * @brief Implementation of the SoundManager class
 * @author Alan Cruz
 * @details This file implements the SoundManager class which handles all sound effects
 *          in the KeyQuest application. It implements a singleton pattern to ensure
 *          only one instance manages all sound effects.
 */

#include "soundmanager.h"
#include <QDebug>

// Initialize static member
SoundManager* SoundManager::m_instance = nullptr;

/**
 * @brief Gets the singleton instance of the SoundManager
 * @return Pointer to the SoundManager instance
 * @details Creates a new instance if one doesn't exist, otherwise returns
 *          the existing instance.
 */
SoundManager* SoundManager::instance()
{
    if (!m_instance) {
        m_instance = new SoundManager();
    }
    return m_instance;
}

/**
 * @brief Constructs a new SoundManager
 * @param parent The parent QObject
 * @details Initializes the button click sound effect and sets up its properties.
 *          The sound is loaded from the application resources and set to 50% volume.
 */
SoundManager::SoundManager(QObject *parent)
    : QObject(parent)
    , m_muted(false)
{
    m_buttonClick.setSource(QUrl("qrc:/soundFiles/buttonClick.wav"));
    m_buttonClick.setVolume(0.5f);  // 50% volume
}

/**
 * @brief Plays the button click sound effect
 * @details Plays the sound effect if sound is not muted.
 *          The sound is played at the volume set in the constructor.
 */
void SoundManager::playButtonClick()
{
    if (!m_muted) {
        m_buttonClick.play();
    }
}

/**
 * @brief Sets whether sound effects are muted
 * @param muted True to mute sound effects, false to unmute
 * @details When muted, no sound effects will play until unmuted.
 */
void SoundManager::setMuted(bool muted)
{
    m_muted = muted;
}

/**
 * @brief Gets the current mute state
 * @return True if sound effects are muted, false otherwise
 */
bool SoundManager::isMuted() const
{
    return m_muted;
} 