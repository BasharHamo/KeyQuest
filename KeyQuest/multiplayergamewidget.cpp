/**
 * @file multiplayergamewidget.cpp
 * @brief Implementation of the MultiplayerGameWidget class for KeyQuest
 * @author Alan Cruz
 * @details This file implements the user interface for the multiplayer game mode,
 *          handling game display, player input, and interaction with the multiplayer game logic.
 */

#include "multiplayergamewidget.h"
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
    , titleLabel(new QLabel(this))
    , descriptionLabel(new QLabel(this))
    , currentPlayerLabel(new QLabel(this))
    , player1ScoreLabel(new QLabel(this))
    , player2ScoreLabel(new QLabel(this))
    , winnerLabel(new QLabel(this))
    , mainLayout(new QVBoxLayout(this))
    , currentTopicId(topicId)
    , chordTimer(new QTimer(this))
{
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

    // Set background color for the widget
    setStyleSheet("QWidget { background-color: rgba(0, 0, 0, 180); }");

    // Scale the main widget itself
    MathUtils::scaleWidget(this, 0, 0, DESIGN_WIDTH/2, DESIGN_HEIGHT/2, 
                          screenWidth, screenHeight, DESIGN_WIDTH, DESIGN_HEIGHT);

    // Use system font instead of hardcoded Arial
    QFont systemFont = QFontDatabase::systemFont(QFontDatabase::GeneralFont);
    
    // Calculate base font size relative to screen height
    int baseFontSize = (9 * screenHeight) / DESIGN_HEIGHT;
    
    // Set up fonts with relative sizes
    QFont titleFont = systemFont;
    titleFont.setPointSize(baseFontSize * 2.5);
    titleFont.setBold(true);
    
    QFont descriptionFont = systemFont;
    descriptionFont.setPointSize(baseFontSize * 2);
    
    QFont playerFont = systemFont;
    playerFont.setPointSize(baseFontSize * 1.8);
    playerFont.setBold(true);
    
    QFont scoreFont = systemFont;
    scoreFont.setPointSize(baseFontSize * 1.6);
    
    QFont winnerFont = systemFont;
    winnerFont.setPointSize(baseFontSize * 2.2);
    winnerFont.setBold(true);

    // Configure title label
    titleLabel->setFont(titleFont);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setWordWrap(true);
    titleLabel->setStyleSheet("QLabel { color: #FFD700; background-color: rgba(0, 0, 0, 180); border-radius: 10px; padding: 5px; }");
    MathUtils::scaleWidget(titleLabel, DESIGN_WIDTH/4 - 300, DESIGN_HEIGHT/20, 600, 120,
                          screenWidth, screenHeight, DESIGN_WIDTH, DESIGN_HEIGHT);

    // Configure description label
    descriptionLabel->setFont(descriptionFont);
    descriptionLabel->setAlignment(Qt::AlignCenter);
    descriptionLabel->setWordWrap(true);
    descriptionLabel->setStyleSheet("QLabel { color: white; background-color: rgba(0, 0, 0, 180); border-radius: 10px; padding: 5px; }");
    MathUtils::scaleWidget(descriptionLabel, DESIGN_WIDTH/4 - 300, DESIGN_HEIGHT/6, 600, 120,
                          screenWidth, screenHeight, DESIGN_WIDTH, DESIGN_HEIGHT);

    // Configure current player label
    currentPlayerLabel->setFont(playerFont);
    currentPlayerLabel->setAlignment(Qt::AlignCenter);
    currentPlayerLabel->setWordWrap(true);
    currentPlayerLabel->setStyleSheet("QLabel { color: #00FF00; background-color: rgba(0, 0, 0, 180); border-radius: 10px; padding: 5px; }");
    MathUtils::scaleWidget(currentPlayerLabel, DESIGN_WIDTH/4 - 300, DESIGN_HEIGHT/3.2, 600, 120,
                          screenWidth, screenHeight, DESIGN_WIDTH, DESIGN_HEIGHT);

    // Configure player 1 score label
    player1ScoreLabel->setFont(scoreFont);
    player1ScoreLabel->setAlignment(Qt::AlignCenter);
    player1ScoreLabel->setStyleSheet("QLabel { color: white; background-color: rgba(40, 40, 40, 180); border-radius: 10px; padding: 5px; }");
    MathUtils::scaleWidget(player1ScoreLabel, DESIGN_WIDTH/4 - 300, DESIGN_HEIGHT/1.9, 600, 120,
                          screenWidth, screenHeight, DESIGN_WIDTH, DESIGN_HEIGHT);

    // Configure player 2 score label
    player2ScoreLabel->setFont(scoreFont);
    player2ScoreLabel->setAlignment(Qt::AlignCenter);
    player2ScoreLabel->setStyleSheet("QLabel { color: white; background-color: rgba(40, 40, 40, 180); border-radius: 10px; padding: 5px; }");
    MathUtils::scaleWidget(player2ScoreLabel, DESIGN_WIDTH/4 - 300, DESIGN_HEIGHT/1.9, 600, 120,
                          screenWidth, screenHeight, DESIGN_WIDTH, DESIGN_HEIGHT);

    // Configure winner label
    winnerLabel->setFont(winnerFont);
    winnerLabel->setAlignment(Qt::AlignCenter);
    winnerLabel->setStyleSheet("QLabel { color: #FFD700; background-color: rgba(0, 0, 0, 180); border-radius: 10px; padding: 5px; }");
    winnerLabel->setWordWrap(true);
    MathUtils::scaleWidget(winnerLabel, DESIGN_WIDTH/4 - 300, DESIGN_HEIGHT/1.6, 600, 100,
                          screenWidth, screenHeight, DESIGN_WIDTH, DESIGN_HEIGHT);
    winnerLabel->hide();

    // Set up main layout with reduced spacing
    mainLayout->setSpacing((10 * screenHeight) / DESIGN_HEIGHT);
    mainLayout->setContentsMargins(
        (20 * screenWidth) / DESIGN_WIDTH,
        (15 * screenHeight) / DESIGN_HEIGHT,
        (20 * screenWidth) / DESIGN_WIDTH,
        (15 * screenHeight) / DESIGN_HEIGHT
    );
    
    // Add widgets to main layout
    mainLayout->addWidget(titleLabel);
    mainLayout->addWidget(descriptionLabel);
    mainLayout->addWidget(currentPlayerLabel);
    mainLayout->addWidget(player1ScoreLabel);
    mainLayout->addWidget(player2ScoreLabel);
    mainLayout->addWidget(winnerLabel);
    mainLayout->addStretch(1);

    setLayout(mainLayout);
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
    QString noteName = noteIndexToName(noteIndex);
    if (!noteName.isEmpty()) {
        processNoteInput(noteName);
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
    if (currentTopicId == MAJOR_MINOR_CHORDS_TOPIC_ID || currentTopicId == TRIAD_TOPIC_ID || currentTopicId == MAJOR_SCALE_ID || currentTopicId == PERFECT_ID || currentTopicId == MELODY_ID ) {
        // For chords, collect notes and wait for more
        QString baseNote = noteName;
        baseNote.chop(1);  // Remove the octave number
        
        if (!currentChordNotes.contains(baseNote)) {
            currentChordNotes.append(baseNote + "4");  // Add back octave 4 consistently
            
            // Restart the timer with a longer window (1 second)
            chordTimer->start(1000);  // Increased from 500ms to 1000ms
            
            // If we have 3 notes (a complete chord), submit immediately
            if (currentChordNotes.size() == 3) {
                submitChord();
            }
        }
    } else {
        // For single notes, submit immediately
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
    
    // Submit the attempt and clear the buffer
    game->playerAttempt(attempt);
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

    titleLabel->setText(title.toUpper());
    descriptionLabel->setText(description);
    currentPlayerLabel->setText(QString("PLAYER %1'S TURN").arg(currentPlayer));
    
    // Update scores with more prominent formatting
    player1ScoreLabel->setText(QString("PLAYER 1: %1 POINTS").arg(player1Score));
    player2ScoreLabel->setText(QString("PLAYER 2: %1 POINTS").arg(player2Score));
    
    // Update the score label colors based on current player
    player1ScoreLabel->setStyleSheet(QString("QLabel { "
        "color: white; "
        "background-color: rgba(%1, 40, 40, 180); "
        "border: 2px solid %2; "
        "border-radius: 15px; "
        "padding: 8px; "
        "}" )
        .arg(currentPlayer == 1 ? "100" : "40")
        .arg(currentPlayer == 1 ? "#FFD700" : "transparent"));
    
    player2ScoreLabel->setStyleSheet(QString("QLabel { "
        "color: white; "
        "background-color: rgba(%1, 40, 40, 180); "
        "border: 2px solid %2; "
        "border-radius: 15px; "
        "padding: 8px; "
        "}" )
        .arg(currentPlayer == 2 ? "100" : "40")
        .arg(currentPlayer == 2 ? "#FFD700" : "transparent"));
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

    // Update UI elements one last time to show final state
    titleLabel->setText("GAME OVER");
    descriptionLabel->setText("Final Results");
    currentPlayerLabel->setText("");
    player1ScoreLabel->setText(QString("PLAYER 1: %1 POINTS").arg(player1Score));
    player2ScoreLabel->setText(QString("PLAYER 2: %1 POINTS").arg(player2Score));
    
    // Reset score label styles to neutral
    const QString finalScoreStyle = "QLabel { color: white; padding: 5px; margin: 2px; border-radius: 8px; background-color: rgba(0, 0, 0, 100); }";
    player1ScoreLabel->setStyleSheet(finalScoreStyle);
    player2ScoreLabel->setStyleSheet(finalScoreStyle);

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

    // Show the message box
    gameOverBox.exec();
    
    // Emit signal with the current topic ID
    emit gameFinished(currentTopicId);
} 
