/**
 * @file lessonswidget.cpp
 * @brief Implementation of the LessonsWidget class for KeyQuest
 * @author Alan Cruz
 * @details This file implements the user interface for the lessons section of KeyQuest,
 *          handling game display, user input, and interaction with the lessons game logic.
 */

#include "lessonswidget.h"
#include "mathutils.h"
#include <QFont>
#include <QFontDatabase>
#include <QMessageBox>
#include <QTimer>
#include <QSizePolicy>
#include <QScreen>
#include <QApplication>

/**
 * @brief Constructor for LessonsWidget
 * @param parent Pointer to the parent widget
 * @param topicId The ID of the topic to load
 * @details Initializes the lessons widget with UI elements, game logic, and timer
 *          for handling chord input. Sets up connections between game signals and UI updates.
 */
LessonsWidget::LessonsWidget(QWidget *parent, int topicId)
    : QWidget(parent)
    , game(nullptr)
    , titleLabel(new QLabel(this))
    , descriptionLabel(new QLabel(this))
    , playerScoreLabel(new QLabel(this))
    , accuracyLabel(new QLabel(this))
    , mainLayout(new QVBoxLayout(this))
    , currentTopicId(topicId)
    , chordTimer(new QTimer(this))
{
    setupUI();

    // Set up chord timer
    chordTimer->setSingleShot(true);
    connect(chordTimer, &QTimer::timeout, this, &LessonsWidget::submitChord);

    game = new Lessonsgame(this, topicId);
    connect(game, &Lessonsgame::updateUI, this, &LessonsWidget::updateGameUI);
    connect(game, &Lessonsgame::gameOver, this, &LessonsWidget::handleGameOver);
    game->startNewRound();
}

/**
 * @brief Destructor for LessonsWidget
 */
LessonsWidget::~LessonsWidget()
{
}

/**
 * @brief Sets up the user interface elements
 * @details Configures all UI elements including labels, fonts, layouts, and styling.
 *          Implements responsive design with scaling based on screen resolution.
 */
void LessonsWidget::setupUI()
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

    QFont accuracyFont = systemFont;
    accuracyFont.setPointSize(baseFontSize * 1.8);
    accuracyFont.setBold(true);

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

    // Configure player 1 score label
    playerScoreLabel->setFont(scoreFont);
    playerScoreLabel->setAlignment(Qt::AlignCenter);
    playerScoreLabel->setStyleSheet("QLabel { color: white; background-color: rgba(40, 40, 40, 180); border-radius: 10px; padding: 5px; }");
    MathUtils::scaleWidget(playerScoreLabel, DESIGN_WIDTH/4 - 300, DESIGN_HEIGHT/1.9, 600, 120,
                           screenWidth, screenHeight, DESIGN_WIDTH, DESIGN_HEIGHT);

    // Configure accuracy label
    accuracyLabel->setFont(accuracyFont);
    accuracyLabel->setAlignment(Qt::AlignCenter);
    accuracyLabel->setStyleSheet("QLabel { color: white; background-color: rgba(40, 40, 40, 180); border-radius: 10px; padding: 5px; }");
    MathUtils::scaleWidget(accuracyLabel, DESIGN_WIDTH/4 - 300, DESIGN_HEIGHT/1.9, 600, 120,
                           screenWidth, screenHeight, DESIGN_WIDTH, DESIGN_HEIGHT);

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
    mainLayout->addWidget(playerScoreLabel);
    mainLayout->addWidget(accuracyLabel);

    mainLayout->addStretch(1);

    setLayout(mainLayout);
}

/**
 * @brief Starts a new game round
 * @details Triggers the start of a new round in the game logic.
 */
void LessonsWidget::startGame()
{
    game->startNewRound();
}

/**
 * @brief Converts a MIDI note index to its corresponding note name
 * @param noteIndex The MIDI note number (60-72)
 * @return The note name as a string (e.g., "C4", "D#4")
 * @details Maps MIDI note numbers to their corresponding note names in the fourth octave.
 */
QString LessonsWidget::noteIndexToName(int noteIndex)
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
void LessonsWidget::handleKeyPressed(int noteIndex)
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
void LessonsWidget::processNoteInput(const QString& noteName)
{
    if (currentTopicId == MAJOR_MINOR_CHORDS_TOPIC_ID || currentTopicId == TRIAD_TOPIC_ID || currentTopicId == MAJOR_SCALE_ID || currentTopicId == PERFECT_ID || currentTopicId == MELODY_ID )
     {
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
void LessonsWidget::submitChord()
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
 * @param playerScore The current player's score
 * @param title The current question title
 * @param description The current question description
 * @param playerAccuracy The current player's accuracy percentage
 * @details Updates all UI elements to reflect the current game state.
 */
void LessonsWidget::updateGameUI(int playerScore, QString title, QString description, double playerAccuracy)
{
    // Safety check - if game is deleted or over, don't update UI
    if (!game) {
        return;
    }

    titleLabel->setText(title.toUpper());
    descriptionLabel->setText(description);

    // Update scores with more prominent formatting
    playerScoreLabel->setText(QString("PLAYER 1: %1 POINTS").arg(playerScore));

    // Update the score label colors based on current player
    playerScoreLabel->setStyleSheet(QString("QLabel { "
                                             "color: white; "
                                             "background-color: rgba(%1, 40, 40, 180); "
                                             "border: 2px solid %2; "
                                             "border-radius: 15px; "
                                             "padding: 8px; "
                                             "}" ));

    accuracyLabel->setText(QString("Accuracy: %1 %").arg(QString::number(playerAccuracy, 'f', 0)));
}

/**
 * @brief Handles the end of the game
 * @param playerScore The final player score
 * @param accuracy The final accuracy percentage
 * @details Cleans up resources and emits the game finished signal.
 */
void LessonsWidget::handleGameOver(int playerScore, double accuracy)
{
    // Stop and disconnect the chord timer
    if (chordTimer) {
        chordTimer->stop();
        disconnect(chordTimer, nullptr, this, nullptr);
    }

    // Clear any pending chord notes
    currentChordNotes.clear();

    // Clean up the game object and disconnect signals
    if (game) {
        game->disconnect();
        game->deleteLater();
        game = nullptr;
    }

    // Update UI elements one last time to show final state
    titleLabel->setText("LESSON COMPLETE");
    descriptionLabel->setText("Final Results");
    playerScoreLabel->setText(QString("SCORE: %1 POINTS").arg(playerScore));
    accuracyLabel->setText(QString("ACCURACY: %1%").arg(QString::number(accuracy, 'f', 1)));

    // Create and show a simple message box
    QMessageBox gameOverBox;
    gameOverBox.setWindowTitle("Lesson Complete");
    gameOverBox.setText(QString("Lesson Complete!\nFinal Score: %1\nAccuracy: %2%")
                       .arg(playerScore)
                       .arg(QString::number(accuracy, 'f', 1)));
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
