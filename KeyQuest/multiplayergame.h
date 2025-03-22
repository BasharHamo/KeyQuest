#ifndef MULTIPLAYERGAME_H
#define MULTIPLAYERGAME_H

#include <QtCore/QString>
#include <QtCore/QObject>

class MultiplayerGame: public QObject
{
    Q_OBJECT
public:
    explicit MultiplayerGame(QObject *parent = nullptr);
    ~MultiplayerGame();

    void startNewRound();
    void playerAttempt(QString playedPattern);

    int getCurrentPlayer() const;
    int getPlayer1Score()const;
    int getPlayer2Score() const;
    QString getCurrentPattern() const;

signals:
    void updateUI(int currentPlayer, int player1Score, int player2Score, QString currentPattern);

private:
    void switchTurn();

    int currentPlayer;
    int player1Score;
    int player2Score;
    QString currentPattern;

};

#endif // MULTIPLAYERGAME_H
