#include "lessonsgame.h"

#include <QRandomGenerator>
#include <QtCore/QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonValue>


Lessonsgame::Lessonsgame(QObject *parent, int topicID)
    : QObject(parent)
    , playerScore(0)
    , currentQuestionIndex(0)
    , gameEnded(false)
    , correctAnswers(0)
    , totalAttempts(0)
    , accuracy(0)
{
    loadQuestions(topicID);

    if (questions.isEmpty()) {
        gameEnded = true;
        return;
    }

    shuffleQuestions();
    startNewRound();
}

Lessonsgame::~Lessonsgame()
{
}

void Lessonsgame::loadQuestions(int topicID)
{
    QFile file(":/resources/questionBank.json");
    if (!file.open(QIODevice::ReadOnly)) {
        return;
    }

    QByteArray data = file.readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject()) {
        return;
    }

    QJsonObject root = doc.object();
    if (!root.contains("topics")) {
        return;
    }

    QJsonArray topics = root["topics"].toArray();

    // Find questions for the specified topic ID
    bool topicFound = false;
    for (const QJsonValue &topicVal : topics) {
        QJsonObject topic = topicVal.toObject();
        int currentTopicId = topic["topicID"].toInt();

        if (currentTopicId == topicID) {
            topicFound = true;
            QJsonArray questionArray = topic["questions"].toArray();

            for (const QJsonValue &questionVal : questionArray) {
                QJsonObject q = questionVal.toObject();
                QuestionLesson question;
                question.questionID = q["questionID"].toInt();
                question.title = q["Title"].toString();
                question.description = q["Description"].toString();

                // Handle the expected input based on whether it's a single note or multiple notes
                QString input = q["ExpectedInput"].toString();
                if (input.contains("-")) {
                    // For chords or sequences, add octave to each note
                    QStringList notes = input.split("-");
                    QStringList notesWithOctave;
                    for (const QString &note : notes) {
                        notesWithOctave.append(note + "4");
                    }
                    question.expectedInput = notesWithOctave.join("-");
                } else {
                    // For single notes, just add octave
                    question.expectedInput = input + "4";
                }

                questions.append(question);
            }
            break;
        }
    }

    if (!topicFound) {
        return;
    }
}

void Lessonsgame::shuffleQuestions()
{
    {
        auto rng = QRandomGenerator::global();
        for (int i = questions.size() - 1; i > 0; --i) {
            int j = rng->bounded(i + 1);
            if (i != j) {
                questions.swapItemsAt(i, j);
            }
        }
    }
}

void Lessonsgame::startNewRound()
{
    if (questions.isEmpty()) {
        gameEnded = true;
        emit gameOver(playerScore, getAccuracy());
        return;
    }

    if (currentQuestionIndex >= questions.size()) {
        gameEnded = true;
        emit gameOver(playerScore, getAccuracy());
        return;
    }

    const QuestionLesson &currentQuestion = questions[currentQuestionIndex];
    currentPattern = currentQuestion.expectedInput;
    currentDescription = currentQuestion.description;

    emit updateUI(playerScore, currentQuestion.title, currentDescription, accuracy);
}

void Lessonsgame::moveToNextQuestion()
{
    currentQuestionIndex++;
    if (currentQuestionIndex >= questions.size()) {
        gameEnded = true;
        emit gameOver(playerScore, getAccuracy());
    } else {
        startNewRound();
    }
}

bool Lessonsgame::areChordsSame(const QString& chord1, const QString& chord2) {
    QStringList notes1 = chord1.split("-");
    QStringList notes2 = chord2.split("-");

    // If lengths are different, chords can't be the same
    if (notes1.size() != notes2.size()) return false;

    // Check if all notes from chord1 exist in chord2
    for (const QString& note : notes1) {
        if (!notes2.contains(note)) return false;
    }

    // If we got here, all notes match (order independent)
    return true;
}

void Lessonsgame::playerAttempt(const QString& attempt)
{
    if (currentQuestionIndex >= questions.size()) {
        return;
    }

    totalAttempts++;
    QuestionLesson currentQuestion = questions[currentQuestionIndex];
    bool isCorrect;

    if (attempt.contains("-")) {
        // For chords, use order-independent comparison
        isCorrect = areChordsSame(attempt, currentQuestion.expectedInput);
    } else {
        // For single notes, use direct comparison
        isCorrect = (attempt == currentQuestion.expectedInput);
    }

    if (isCorrect) {
        playerScore += 10;
        correctAnswers++;
        accuracy =getAccuracy();
    }

    accuracy = getAccuracy();

    // Move to next question regardless of correctness
    moveToNextQuestion();
}

int Lessonsgame::getPlayerScore() const {return playerScore; }
QString Lessonsgame::getCurrentPattern() const { return currentPattern; }
QString Lessonsgame::getCurrentDescription() const { return currentDescription; }
bool Lessonsgame::isGameOver() const { return gameEnded; }

double Lessonsgame::getAccuracy() const
{
    if (totalAttempts == 0) return 0.0;
    return (static_cast<double>(correctAnswers) / totalAttempts) * 100.0;
}



