/**
 * @file soundmanager.h
 * @brief Header file for the SoundManager class
 * @author Alan Cruz
 * @details This file defines the SoundManager class which handles all sound effects
 *          in the KeyQuest application. It implements a singleton pattern to ensure
 *          only one instance manages all sound effects.
 */

#ifndef SOUNDMANAGER_H
#define SOUNDMANAGER_H

#include <QSoundEffect>
#include <QObject>

/**
 * @brief Manages sound effects throughout the application
 * 
 * The SoundManager class is responsible for playing sound effects like button clicks.
 * It implements a singleton pattern to ensure only one instance exists and manages
 * all sound effects in the application.
 */
class SoundManager : public QObject
{
    Q_OBJECT
public:
    /**
     * @brief Gets the singleton instance of the SoundManager
     * @return Pointer to the SoundManager instance
     */
    static SoundManager* instance();

    /**
     * @brief Plays the button click sound effect
     * @details Plays a short click sound when a button is pressed.
     *          The sound will only play if sound is not muted.
     */
    void playButtonClick();

    /**
     * @brief Sets whether sound effects are muted
     * @param muted True to mute sound effects, false to unmute
     */
    void setMuted(bool muted);

    /**
     * @brief Gets the current mute state
     * @return True if sound effects are muted, false otherwise
     */
    bool isMuted() const;

private:
    /**
     * @brief Private constructor to enforce singleton pattern
     * @param parent The parent QObject
     */
    explicit SoundManager(QObject *parent = nullptr);

    static SoundManager* m_instance;  ///< The singleton instance
    QSoundEffect m_buttonClick;      ///< Sound effect for button clicks
    bool m_muted;                    ///< Whether sound effects are muted
};

#endif // SOUNDMANAGER_H 