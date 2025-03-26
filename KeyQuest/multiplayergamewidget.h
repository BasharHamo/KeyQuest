#ifndef MULTIPLAYERGAMEWIDGET_H
#define MULTIPLAYERGAMEWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QMessageBox>
#include "multiplayergame.h"
#include <QtCore/QTimer>

class MultiplayerGameWidget : public QWidget
{
    Q_OBJECT
public:
    // Topic IDs
    static const int GENERAL_TOPIC_ID = 101;
    static const int MAJOR_MINOR_CHORDS_TOPIC_ID = 102;
    static const int TRIAD_TOPIC_ID = 103;
    static const int MAJOR_SCALE_ID = 104;
    static const int PERFECT_ID = 105;
    static const int MELODY_ID = 106;

    explicit MultiplayerGameWidget(QWidget *parent = nullptr, int topicId = GENERAL_TOPIC_ID);
    ~MultiplayerGameWidget();

public slots:
    void handleKeyPressed(int noteIndex);
    void updateGameUI(int currentPlayer, int player1Score, int player2Score, QString title, QString description);
    void handleGameOver(int player1Score, int player2Score);

signals:
    void gameFinished(int topicId);

private:
    void setupUI();
    void startGame();
    QString noteIndexToName(int noteIndex);
    void processNoteInput(const QString& noteName);
    void submitChord();

    MultiplayerGame *game;
    QLabel *titleLabel;
    QLabel *descriptionLabel;
    QLabel *currentPlayerLabel;
    QLabel *player1ScoreLabel;
    QLabel *player2ScoreLabel;
    QLabel *winnerLabel;
    QVBoxLayout *mainLayout;
    int currentTopicId;
    
    // For handling chords
    QStringList currentChordNotes;
    static const int CHORD_TIMEOUT_MS = 500;  // Time window for chord input
    QTimer* chordTimer;
};

#endif // MULTIPLAYERGAMEWIDGET_H 
