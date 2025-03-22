#include "multiplayergame.h"
#include <QDebug>
#include <QRandomGenerator>

MultiplayerGame::MultiplayerGame(QObject *parent)
    : QObject(parent)
    , currentPlayer(1)
    , player1Score(0)
    , player2Score(0)
{
}

MultiplayerGame::~MultiplayerGame()
{
}

void MultiplayerGame::startNewRound()
{
    QStringList randomPatterns = {"C4", "D4", "E4", "F4", "G4", "A4", "B4", "C5"};
    int index = QRandomGenerator::global()->bounded(randomPatterns.size());
    currentPattern = randomPatterns[index];

    // Emit the current game state
    emit updateUI(currentPlayer, player1Score, player2Score, currentPattern);
}

void MultiplayerGame::playerAttempt(QString playedPattern)
{
    bool correct = (playedPattern == currentPattern);
    
    // Update score if correct
    if (correct) {
        if (currentPlayer == 1) {
            player1Score += 10;
            qDebug() << "Correct, Player 1";
        } else {
            player2Score += 10;
            qDebug() << "Correct, Player 2";
        }
    } else {
        qDebug() << "Wrong, Player" << currentPlayer;
    }

    // Switch turns
    switchTurn();
    
    // Emit the updated game state before starting new round
    emit updateUI(currentPlayer, player1Score, player2Score, currentPattern);
    
    // Start new round
    startNewRound();
}

void MultiplayerGame::switchTurn()
{
    currentPlayer = (currentPlayer == 1) ? 2 : 1;
}

int MultiplayerGame::getCurrentPlayer()  const {return currentPlayer; }
int MultiplayerGame::getPlayer1Score()  const   {return player1Score; }
int MultiplayerGame::getPlayer2Score() const    {return player2Score; }
QString MultiplayerGame::getCurrentPattern() const {return currentPattern; }


