#ifndef MULTIPLAYERGAME_H
#define MULTIPLAYERGAME_H

#include <QtCore/QString>
#include <QtCore/QObject>
#include <QJsonDocument>
#include <QtCore/QJsonObject>
#include <QtCore/QJsonArray>
#include <QVector>

struct Question {
    int questionID;
    QString title;
    QString description;
    QString expectedInput;
};

class MultiplayerGame: public QObject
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

    explicit MultiplayerGame(QObject *parent = nullptr, int topicID = GENERAL_TOPIC_ID);
    ~MultiplayerGame();

    void startNewRound();
    void playerAttempt(const QString& playedPattern);

    int getCurrentPlayer() const;
    int getPlayer1Score() const;
    int getPlayer2Score() const;
    QString getCurrentPattern() const;
    QString getCurrentDescription() const;
    bool isGameOver() const;

signals:
    void updateUI(int currentPlayer, int player1Score, int player2Score, QString currentPattern, QString description);
    void gameOver(int player1Score, int player2Score);

private:
    void switchTurn();
    void loadQuestions(int topicID);
    void shuffleQuestions();
    bool areChordsSame(const QString& chord1, const QString& chord2);

    int currentPlayer;
    int player1Score;
    int player2Score;
    QString currentPattern;
    QString currentDescription;
    
    QVector<Question> questions;
    int currentQuestionIndex;
    bool gameEnded;
};

#endif // MULTIPLAYERGAME_H
