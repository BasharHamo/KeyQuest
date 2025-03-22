#ifndef MULTIPLAYERGAMEWIDGET_H
#define MULTIPLAYERGAMEWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>
#include "multiplayergame.h"

class MultiplayerGameWidget : public QWidget
{
    Q_OBJECT
public:
    explicit MultiplayerGameWidget(QWidget *parent = nullptr);
    ~MultiplayerGameWidget();

public slots:
    void handleKeyPressed(int noteIndex);
    void updateGameUI(int currentPlayer, int player1Score, int player2Score, QString currentPattern);

private:
    void setupUI();
    void startGame();
    QString noteIndexToName(int noteIndex);

    MultiplayerGame *game;
    QLabel *currentPlayerLabel;
    QLabel *player1ScoreLabel;
    QLabel *player2ScoreLabel;
    QLabel *patternLabel;
    QVBoxLayout *mainLayout;
};

#endif // MULTIPLAYERGAMEWIDGET_H 