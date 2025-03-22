#include "multiplayergamewidget.h"
#include <QFont>

MultiplayerGameWidget::MultiplayerGameWidget(QWidget *parent)
    : QWidget(parent)
    , game(new MultiplayerGame(this))
    , currentPlayerLabel(new QLabel(this))
    , player1ScoreLabel(new QLabel(this))
    , player2ScoreLabel(new QLabel(this))
    , patternLabel(new QLabel(this))
    , mainLayout(new QVBoxLayout(this))
{
    setupUI();
    connect(game, &MultiplayerGame::updateUI, this, &MultiplayerGameWidget::updateGameUI);
    startGame();
}

MultiplayerGameWidget::~MultiplayerGameWidget()
{
}

void MultiplayerGameWidget::setupUI()
{
    // Set up fonts
    QFont titleFont("Arial", 18, QFont::Bold);
    QFont normalFont("Arial", 18);

    // Configure labels
    currentPlayerLabel->setFont(titleFont);
    currentPlayerLabel->setAlignment(Qt::AlignCenter);

    player1ScoreLabel->setFont(normalFont);
    player1ScoreLabel->setAlignment(Qt::AlignCenter);

    player2ScoreLabel->setFont(normalFont);
    player2ScoreLabel->setAlignment(Qt::AlignCenter);

    patternLabel->setFont(titleFont);
    patternLabel->setAlignment(Qt::AlignCenter);

    // Add widgets to layout
    mainLayout->addWidget(currentPlayerLabel);
    mainLayout->addWidget(player1ScoreLabel);
    mainLayout->addWidget(player2ScoreLabel);
    mainLayout->addWidget(patternLabel);
    mainLayout->setAlignment(Qt::AlignCenter);

    // Set some spacing
    mainLayout->setSpacing(20);
    mainLayout->setContentsMargins(20, 20, 20, 20);

    setLayout(mainLayout);
}

void MultiplayerGameWidget::startGame()
{
    game->startNewRound();
}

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

void MultiplayerGameWidget::handleKeyPressed(int noteIndex)
{
    QString noteName = noteIndexToName(noteIndex);
    if (!noteName.isEmpty()) {
        game->playerAttempt(noteName);
    }
}

void MultiplayerGameWidget::updateGameUI(int currentPlayer, int player1Score, int player2Score, QString currentPattern)
{
    // Update all UI elements with the current game state
    currentPlayerLabel->setText(QString("Player %1's Turn").arg(currentPlayer));
    player1ScoreLabel->setText(QString("Player 1 Score: %1").arg(player1Score));
    player2ScoreLabel->setText(QString("Player 2 Score: %1").arg(player2Score));
    patternLabel->setText(QString("Play Note: %1").arg(currentPattern));
    
    // Force an immediate update
    currentPlayerLabel->update();
    player1ScoreLabel->update();
    player2ScoreLabel->update();
    patternLabel->update();
    
    // Make sure the widget is visible
    show();
} 
