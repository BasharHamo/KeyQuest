#include "multiplayergame.h"
#include <QDebug>
#include <QRandomGenerator>
#include <QtCore/QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonValue>
#include <algorithm>

MultiplayerGame::MultiplayerGame(QObject *parent, int topicID)
    : QObject(parent)
    , currentPlayer(1)
    , player1Score(0)
    , player2Score(0)
    , currentQuestionIndex(0)
    , gameEnded(false)
{
    qDebug() << "Creating new game with topic ID:" << topicID;
    loadQuestions(topicID);
    
    if (questions.isEmpty()) {
        qDebug() << "No questions loaded, game cannot start";
        gameEnded = true;
        return;
    }
    
    qDebug() << "Loaded" << questions.size() << "questions";
    shuffleQuestions();
    startNewRound();
}

MultiplayerGame::~MultiplayerGame()
{
}

void MultiplayerGame::loadQuestions(int topicID)
{
    QFile file(":/resources/questionBank.json");
    if (!file.open(QIODevice::ReadOnly)) {
        qDebug() << "Could not open question bank file";
        return;
    }

    QByteArray data = file.readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject()) {
        qDebug() << "Invalid JSON format in question bank";
        return;
    }

    QJsonObject root = doc.object();
    if (!root.contains("topics")) {
        qDebug() << "No topics found in question bank";
        return;
    }

    QJsonArray topics = root["topics"].toArray();
    qDebug() << "Found" << topics.size() << "topics in question bank";

    // Find questions for the specified topic ID
    bool topicFound = false;
    for (const QJsonValue &topicVal : topics) {
        QJsonObject topic = topicVal.toObject();
        int currentTopicId = topic["topicID"].toInt();
        qDebug() << "Checking topic ID:" << currentTopicId;
        
        if (currentTopicId == topicID) {
            topicFound = true;
            QJsonArray questionArray = topic["questions"].toArray();
            qDebug() << "Found matching topic with" << questionArray.size() << "questions";
            
            for (const QJsonValue &questionVal : questionArray) {
                QJsonObject q = questionVal.toObject();
                Question question;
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
                
                qDebug() << "Loaded question:" << question.title 
                         << "Expected input:" << question.expectedInput;
                questions.append(question);
            }
            break;
        }
    }

    if (!topicFound) {
        qDebug() << "Topic ID" << topicID << "not found in question bank";
    }
    
    qDebug() << "Total questions loaded:" << questions.size();
}

void MultiplayerGame::shuffleQuestions()
{
    auto rng = QRandomGenerator::global();
    for (int i = questions.size() - 1; i > 0; --i) {
        int j = rng->bounded(i + 1);
        if (i != j) {
            questions.swapItemsAt(i, j);
        }
    }
}

void MultiplayerGame::startNewRound()
{
    qDebug() << "Starting new round, current index:" << currentQuestionIndex << "total questions:" << questions.size();
    
    if (questions.isEmpty()) {
        qDebug() << "No questions available, ending game";
        gameEnded = true;
        emit gameOver(player1Score, player2Score);
        return;
    }

    if (currentQuestionIndex >= questions.size()) {
        qDebug() << "Reached end of questions, ending game";
        gameEnded = true;
        emit gameOver(player1Score, player2Score);
        return;
    }

    const Question &currentQuestion = questions[currentQuestionIndex];
    currentPattern = currentQuestion.expectedInput;
    currentDescription = currentQuestion.description;

    qDebug() << "New round - Question:" << currentQuestion.title 
             << "Pattern:" << currentPattern 
             << "Player:" << currentPlayer;

    emit updateUI(currentPlayer, player1Score, player2Score, currentQuestion.title, currentDescription);
}

bool MultiplayerGame::areChordsSame(const QString& chord1, const QString& chord2) {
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

void MultiplayerGame::playerAttempt(const QString& attempt)
{
    if (currentQuestionIndex >= questions.size()) {
        return;
    }

    Question currentQuestion = questions[currentQuestionIndex];
    bool isCorrect;
    
    if (attempt.contains("-")) {
        // For chords, use order-independent comparison
        isCorrect = areChordsSame(attempt, currentQuestion.expectedInput);
    } else {
        // For single notes, use direct comparison
        isCorrect = (attempt == currentQuestion.expectedInput);
    }

    if (isCorrect) {
        // Update score for current player
        if (currentPlayer == 1) {
            player1Score += 10;
        } else {
            player2Score += 10;
        }
        
        // Move to next question
        currentQuestionIndex++;
        
        // Switch players
        currentPlayer = (currentPlayer == 1) ? 2 : 1;
        
        if (currentQuestionIndex >= questions.size()) {
            emit gameOver(player1Score, player2Score);
        } else {
            emit updateUI(currentPlayer, player1Score, player2Score,
                         questions[currentQuestionIndex].title,
                         questions[currentQuestionIndex].description);
        }
    } else {
        // Switch players on wrong answer
        currentPlayer = (currentPlayer == 1) ? 2 : 1;
        emit updateUI(currentPlayer, player1Score, player2Score,
                     questions[currentQuestionIndex].title,
                     questions[currentQuestionIndex].description);
    }
}

int MultiplayerGame::getCurrentPlayer() const { return currentPlayer; }
int MultiplayerGame::getPlayer1Score() const { return player1Score; }
int MultiplayerGame::getPlayer2Score() const { return player2Score; }
QString MultiplayerGame::getCurrentPattern() const { return currentPattern; }
QString MultiplayerGame::getCurrentDescription() const { return currentDescription; }
bool MultiplayerGame::isGameOver() const { return gameEnded; }


