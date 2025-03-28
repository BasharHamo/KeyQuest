/**
 * @file soundmanager.cpp
 * @brief Implementation of the SoundManager class
 * @author Alan Cruz
 * @details This file implements the SoundManager class which handles all sound effects
 *          and background music in the KeyQuest application. It implements a singleton
 *          pattern to ensure only one instance manages all audio.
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
 * @details Initializes the button click sound effect and background music player.
 *          Sets up the background music tracks and connects signals.
 */
SoundManager::SoundManager(QObject *parent)
    : QObject(parent)
    , m_muted(false)
    , m_currentTrack(0)
    , m_audioOutput(new QAudioOutput(this))
{
    // Set up button click sound
    m_buttonClick.setSource(QUrl("qrc:/sounds/soundFiles/buttonClick.wav"));
    m_buttonClick.setVolume(0.5f);  // 50% volume

    // Set up background music tracks
    m_backgroundTracks << "qrc:/sounds/soundFiles/anoen.mp3"
                      << "qrc:/sounds/soundFiles/quend.mp3";

    // Set up background music player
    m_audioOutput->setVolume(0.3f);  // 30% volume for background music
    m_backgroundMusic.setAudioOutput(m_audioOutput);
    
    connect(&m_backgroundMusic, &QMediaPlayer::mediaStatusChanged,
            this, &SoundManager::handleMusicEnd);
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
    if (muted) {
        m_backgroundMusic.pause();
    } else {
        m_backgroundMusic.play();
    }
}

/**
 * @brief Gets the current mute state
 * @return True if sound effects are muted, false otherwise
 */
bool SoundManager::isMuted() const
{
    return m_muted;
}

/**
 * @brief Starts playing background music
 * @details Plays the background music tracks in sequence.
 *          The music will only play if not muted.
 */
void SoundManager::startBackgroundMusic()
{
    if (!m_muted && m_backgroundMusic.playbackState() != QMediaPlayer::PlayingState) {
        switchToNextTrack();
        m_backgroundMusic.play();
    }
}

/**
 * @brief Stops playing background music
 */
void SoundManager::stopBackgroundMusic()
{
    m_backgroundMusic.stop();
    m_currentTrack = 0;
}

/**
 * @brief Pauses background music
 */
void SoundManager::pauseBackgroundMusic()
{
    m_backgroundMusic.pause();
}

/**
 * @brief Resumes background music
 */
void SoundManager::resumeBackgroundMusic()
{
    if (!m_muted) {
        m_backgroundMusic.play();
    }
}

/**
 * @brief Handles the end of a music track
 * @details Switches to the next track in the playlist
 */
void SoundManager::handleMusicEnd(QMediaPlayer::MediaStatus status)
{
    if (status == QMediaPlayer::EndOfMedia) {
        switchToNextTrack();
        if (!m_muted) {
            m_backgroundMusic.play();
        }
    }
}

/**
 * @brief Switches to the next background music track
 */
void SoundManager::switchToNextTrack()
{
    m_currentTrack = (m_currentTrack + 1) % m_backgroundTracks.size();
    m_backgroundMusic.setSource(QUrl(m_backgroundTracks[m_currentTrack]));
} 