/**
 * @file multiplayergamewidget.cpp
 * @brief Implementation of the MultiplayerGameWidget class for KeyQuest
 * @author Alan Cruz
 * @details This file implements the user interface for the multiplayer game mode,
 *          handling game display, player input, and interaction with the multiplayer game logic.
 */

#include "multiplayergamewidget.h"
#include "pianowidget.h"
#include "mathutils.h"
#include <QFont>
#include <QFontDatabase>
#include <QMessageBox>
#include <QTimer>
#include <QDebug>
#include <QSizePolicy>
#include <QScreen>
#include <QApplication>

/**
 * @brief Constructor for MultiplayerGameWidget
 * @param parent Pointer to the parent widget
 * @param topicId The ID of the topic to load
 * @details Initializes the multiplayer game widget with UI elements, game logic,
 *          and timer for handling chord input. Sets up connections between game
 *          signals and UI updates.
 */
MultiplayerGameWidget::MultiplayerGameWidget(QWidget *parent, int topicId)
    : QWidget(parent)
    , game(nullptr)
    , winnerLabel(new QLabel(this))
    , mainLayout(new QVBoxLayout(this))
    , currentTopicId(topicId)
    , chordTimer(new QTimer(this))
    , isProcessingSubmission(false)
{
    // Find the labels from the UI
    titleLabelLocal = parent->findChild<QLabel*>("titleLabelLocal");
    descriptionLabelLocal = parent->findChild<QLabel*>("descriptionLabelLocal");
    currentPlayerLabelLocal = parent->findChild<QLabel*>("currentPlayerLabelLocal");
    player1ScoreLabelLocal = parent->findChild<QLabel*>("player1ScoreLabelLocal");
    player2ScoreLabelLocal = parent->findChild<QLabel*>("player2ScoreLabelLocal");

    // Debug output for piano initialization
    auto piano = PianoWidget::instance();
    if (!piano) {
        qDebug() << "Warning: Piano instance is null during initialization!";
    } else {
        qDebug() << "Piano instance created successfully";
    }

    setupUI();
    
    // Set up chord timer
    chordTimer->setSingleShot(true);
    connect(chordTimer, &QTimer::timeout, this, &MultiplayerGameWidget::submitChord);
    
    game = new MultiplayerGame(this, topicId);
    connect(game, &MultiplayerGame::updateUI, this, &MultiplayerGameWidget::updateGameUI);
    connect(game, &MultiplayerGame::gameOver, this, &MultiplayerGameWidget::handleGameOver);
    game->startNewRound();
}

/**
 * @brief Destructor for MultiplayerGameWidget
 */
MultiplayerGameWidget::~MultiplayerGameWidget()
{
}

/**
 * @brief Sets up the user interface elements
 * @details Configures all UI elements including labels, fonts, layouts, and styling.
 *          Implements responsive design with scaling based on screen resolution.
 */
void MultiplayerGameWidget::setupUI()
{
    // Get screen dimensions
    QScreen *screen = QApplication::primaryScreen();
    int screenWidth = screen->geometry().width();
    int screenHeight = screen->geometry().height();
    
    // Design resolution (assuming 1920x1080 as base)
    const int DESIGN_WIDTH = 1920;
    const int DESIGN_HEIGHT = 1080;

    // Use system font instead of hardcoded Arial
    QFont systemFont = QFontDatabase::systemFont(QFontDatabase::GeneralFont);
    
    // Set up fonts with relative sizes
    QFont titleFont = systemFont;
    titleFont.setPointSize(40);
    titleFont.setBold(true);
    
    QFont descriptionFont = systemFont;
    descriptionFont.setPointSize(40);
    descriptionFont.setBold(true);
    
    QFont currentPlayerFont = systemFont;
    currentPlayerFont.setPointSize(40);
    currentPlayerFont.setBold(true);

    QFont scoreFont = systemFont;
    scoreFont.setPointSize(30);
    scoreFont.setBold(true);
    
    QFont winnerFont = systemFont;
    winnerFont.setPointSize(12);
    winnerFont.setBold(true);

    if (titleLabelLocal) {
        titleLabelLocal->setFont(titleFont);
        titleLabelLocal->setStyleSheet("QLabel { color: rgb(103, 49, 0); }");
    }

    if (descriptionLabelLocal) {
        descriptionLabelLocal->setFont(descriptionFont);
        descriptionLabelLocal->setStyleSheet("QLabel { color: rgb(103, 49, 0); }");
    }

    if (currentPlayerLabelLocal) {
        currentPlayerLabelLocal->setFont(currentPlayerFont);
        currentPlayerLabelLocal->setAlignment(Qt::AlignCenter);  // Center both horizontally and vertically
        currentPlayerLabelLocal->setStyleSheet("QLabel { color: rgb(103, 49, 0); }");
    }

    if (player1ScoreLabelLocal) {
        player1ScoreLabelLocal->setFont(scoreFont);
        player1ScoreLabelLocal->setStyleSheet("QLabel { color: rgb(103, 49, 0); }");
    }

    if (player2ScoreLabelLocal) {
        player2ScoreLabelLocal->setFont(scoreFont);
        player2ScoreLabelLocal->setStyleSheet("QLabel { color: rgb(103, 49, 0); }");
    }
    
    // Ensure piano is properly attached
    auto piano = PianoWidget::instance();
    if (piano) {
        // Find the piano placeholder in the parent widget
        QFrame* pianoPlaceholder = parentWidget()->findChild<QFrame*>("pianoLocalPlaceholder");
        if (pianoPlaceholder) {
            qDebug() << "Found piano placeholder, attaching piano widget";
            piano->attachToPlaceholder(pianoPlaceholder);
            connect(piano, &PianoWidget::keyPressed, this, &MultiplayerGameWidget::handleKeyPressed);
            connect(piano, &PianoWidget::keyReleased, this, &MultiplayerGameWidget::handleKeyReleased);
        } else {
            qDebug() << "Error: Could not find piano placeholder!";
        }
    } else {
        qDebug() << "Error: Piano instance is null in setupUI!";
    }
}

/**
 * @brief Starts a new game round
 * @details Triggers the start of a new round in the game logic.
 */
void MultiplayerGameWidget::startGame()
{
    game->startNewRound();
}

/**
 * @brief Converts a MIDI note index to its corresponding note name
 * @param noteIndex The MIDI note number (60-72)
 * @return The note name as a string (e.g., "C4", "D#4")
 * @details Maps MIDI note numbers to their corresponding note names in the fourth octave.
 */
QString MultiplayerGameWidget::noteIndexToName(int noteIndex)
{
    // MIDI note numbers to note names mapping
    // White keys: 60, 62, 64, 65, 67, 69, 71, 72 (C4 to C5)
    // Black keys: 61, 63, 66, 68, 70 (C#4 to A#4)
    switch (noteIndex) {
        case 60: return "C4";
        case 61: return "C#4";
        case 62: return "D4";
        case 63: return "D#4";
        case 64: return "E4";
        case 65: return "F4";
        case 66: return "F#4";
        case 67: return "G4";
        case 68: return "G#4";
        case 69: return "A4";
        case 70: return "A#4";
        case 71: return "B4";
        case 72: return "C5";
        default: return QString();
    }
}

/**
 * @brief Handles keyboard input for note playing
 * @param noteIndex The MIDI note number pressed
 * @details Processes keyboard input and converts it to note names for game logic.
 */
void MultiplayerGameWidget::handleKeyPressed(int noteIndex)
{
    // If we're currently processing a submission, ignore new key presses
    if (isProcessingSubmission) {
        return;
    }

    // For single note mode, if we already have a key pressed, ignore new presses
    if (currentTopicId != MAJOR_MINOR_CHORDS_TOPIC_ID && 
        currentTopicId != TRIAD_TOPIC_ID && 
        currentTopicId != MAJOR_SCALE_ID && 
        currentTopicId != PERFECT_ID && 
        currentTopicId != MELODY_ID) {
        if (!currentlyPressedKeys.isEmpty()) {
            return;
        }
    }

    // Add to currently pressed keys set
    currentlyPressedKeys.insert(noteIndex);
    
    QString noteName = noteIndexToName(noteIndex);
    if (!noteName.isEmpty()) {
        processNoteInput(noteName);
    }
}

void MultiplayerGameWidget::handleKeyReleased(int noteIndex)
{
    // Remove from currently pressed keys set
    currentlyPressedKeys.remove(noteIndex);
    
    // If all keys are released, we can accept new submissions
    if (currentlyPressedKeys.isEmpty()) {
        isProcessingSubmission = false;
    }
}

/**
 * @brief Processes note input from the keyboard
 * @param noteName The name of the note played
 * @details Handles both single note and chord inputs based on the current topic.
 *          For chords, collects notes until a complete chord is formed or timeout occurs.
 */
void MultiplayerGameWidget::processNoteInput(const QString& noteName)
{
    if (currentTopicId == MAJOR_MINOR_CHORDS_TOPIC_ID || 
        currentTopicId == TRIAD_TOPIC_ID || 
        currentTopicId == MAJOR_SCALE_ID || 
        currentTopicId == PERFECT_ID || 
        currentTopicId == MELODY_ID) {
        
        // For chords, collect notes and wait for more
        QString baseNote = noteName;
        baseNote.chop(1);  // Remove the octave number
        
        // Only add the note if it's not already in the chord
        if (!currentChordNotes.contains(baseNote + "4")) {
            currentChordNotes.append(baseNote + "4");  // Add back octave 4 consistently
            
            // Restart the timer with a longer window (1 second)
            chordTimer->start(1000);
            
            // If we have 3 notes (a complete chord), submit after a short delay
            if (currentChordNotes.size() == 3) {
                isProcessingSubmission = true;  // Prevent new submissions until keys are released
                submitChord();
            }
        }
    } else {
        // For single notes, we only get here if exactly one key is pressed
        isProcessingSubmission = true;  // Prevent new submissions until key is released
        game->playerAttempt(noteName);
    }
}

/**
 * @brief Submits a collected chord to the game logic
 * @details Processes collected notes into a chord and submits it to the game.
 *          Clears the chord buffer after submission.
 */
void MultiplayerGameWidget::submitChord()
{
    if (currentChordNotes.isEmpty()) {
        return;
    }
    
    // Sort the notes (they all have octave 4 now)
    currentChordNotes.sort();
    QString attempt = currentChordNotes.join("-");
    
    // Submit the attempt and get the result
    bool isCorrect = game->playerAttempt(attempt);
    
    // Store the played notes for the timer callback
    QStringList playedNotes = currentChordNotes;
    
    // Clear the chord buffer
    currentChordNotes.clear();
}

/**
 * @brief Updates the game UI with current game state
 * @param currentPlayer The current player's turn number
 * @param player1Score Player 1's current score
 * @param player2Score Player 2's current score
 * @param title The current question title
 * @param description The current question description
 * @details Updates all UI elements to reflect the current game state.
 */
void MultiplayerGameWidget::updateGameUI(int currentPlayer, int player1Score, int player2Score, QString title, QString description)
{
    // Safety check - if game is deleted or over, don't update UI
    if (!game) {
        return;
    }

    // Clear any existing chord notes when updating UI (new pattern)
    currentChordNotes.clear();
    
    titleLabelLocal->setText(title.toUpper());
    descriptionLabelLocal->setText(description);
    currentPlayerLabelLocal->setText(QString("%1").arg(currentPlayer));
    player1ScoreLabelLocal->setText(QString("%1").arg(player1Score));
    player2ScoreLabelLocal->setText(QString("%1").arg(player2Score));
}

/**
 * @brief Handles the end of the game
 * @param player1Score Player 1's final score
 * @param player2Score Player 2's final score
 * @details Determines the winner, displays the result, and emits the game finished signal.
 */
void MultiplayerGameWidget::handleGameOver(int player1Score, int player2Score)
{
    // Clean up the game object and disconnect signals
    if (game) {
        game->disconnect();
        delete game;
        game = nullptr;
    }

    // Disconnect piano signals from this widget
    auto piano = PianoWidget::instance();
    if (piano) {
        disconnect(piano, &PianoWidget::keyPressed, this, &MultiplayerGameWidget::handleKeyPressed);
    }

    // Update UI elements one last time to show final state
    titleLabelLocal->setText("GAME OVER");
    descriptionLabelLocal->setText("Final Results");
    currentPlayerLabelLocal->setText("");
    player1ScoreLabelLocal->setText(QString("%1").arg(player1Score));
    player2ScoreLabelLocal->setText(QString("%1").arg(player2Score));
    

    // Prepare the winner text
    QString winnerText;
    if (player1Score > player2Score) {
        winnerText = QString("Player 1 Wins!\nFinal Score: %1 - %2").arg(player1Score).arg(player2Score);
    } else if (player2Score > player1Score) {
        winnerText = QString("Player 2 Wins!\nFinal Score: %1 - %2").arg(player2Score).arg(player1Score);
    } else {
        winnerText = QString("It's a Tie!\nFinal Score: %1 - %1").arg(player1Score);
    }

    // Create and show a simple message box
    QMessageBox gameOverBox;
    gameOverBox.setWindowTitle("Game Over");
    gameOverBox.setText(winnerText);
    gameOverBox.setStandardButtons(QMessageBox::Ok);
    gameOverBox.setDefaultButton(QMessageBox::Ok);
    
    // Use a simpler style
    gameOverBox.setStyleSheet(
        "QMessageBox {"
        "    background-color: #2D2D2D;"
        "}"
        "QMessageBox QLabel {"
        "    color: white;"
        "    font-size: 14pt;"
        "    min-width: 200px;"
        "    padding: 10px;"
        "}"
        "QPushButton {"
        "    background-color: #4a4a4a;"
        "    color: white;"
        "    border: none;"
        "    padding: 8px 16px;"
        "    border-radius: 4px;"
        "}"
    );

    gameOverBox.exec();
    
    // Emit signal with the current topic ID
    emit gameFinished(currentTopicId);
} 
