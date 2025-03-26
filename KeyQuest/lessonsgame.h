#ifndef LESSONSGAME_H
#define LESSONSGAME_H

#include <QtCore/QString>
#include <QtCore/QObject>
#include <QJsonDocument>
#include <QtCore/QJsonObject>
#include <QtCore/QJsonArray>
#include <QVector>

struct QuestionLesson {
    int questionID;
    QString title;
    QString description;
    QString expectedInput;
};


class Lessonsgame: public QObject
{
    Q_OBJECT
public:
    static const int GENERAL_TOPIC_ID = 101;
    static const int MAJOR_MINOR_CHORDS_TOPIC_ID = 102;
    static const int TRIAD_TOPIC_ID = 103;
    static const int MAJOR_SCALE_ID = 104;
    static const int PERFECT_ID = 105;
    static const int MELODY_ID = 106;

    explicit Lessonsgame(QObject *parent = nullptr, int topicID = GENERAL_TOPIC_ID);
    ~Lessonsgame();

    void startNewRound();
    void playerAttempt(const QString& playedPattern);

    int getPlayerScore() const;
    QString getCurrentPattern() const;
    QString getCurrentDescription() const;
    bool isGameOver() const;
    double getAccuracy() const;

signals:
    void updateUI(int playerScore, QString currentpattern, QString description, double accuracy);
    void gameOver(int playerScore, double accuracy);

private:
    void switchTurn();
    void loadQuestions(int topicID);
    void shuffleQuestions();
    bool areChordsSame(const QString& chord1, const QString& chord2);
    void moveToNextQuestion();

    int playerScore;
    QString currentPattern;
    QString currentDescription;

    QVector<QuestionLesson> questions;
    int currentQuestionIndex;
    bool gameEnded;
    
    // Accuracy tracking
    int correctAnswers;
    int totalAttempts;
    double accuracy;
};

#endif // LESSONSGAME_H
