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

void MultiplayerGame::playerAttempt(QString playedPattern)
{
    if (gameEnded) return;

    bool correct = (playedPattern == currentPattern);
    
    if (correct) {
        // Award points and move to next question only if correct
        if (currentPlayer == 1) {
            player1Score += 10;
            qDebug() << "Correct, Player 1";
        } else {
            player2Score += 10;
            qDebug() << "Correct, Player 2";
        }
        
        // Only switch turns and move to next question if answer was correct
        switchTurn();
        currentQuestionIndex++;
        startNewRound();
    } else {
        qDebug() << "Wrong, Player" << currentPlayer;
        // For wrong answers, just switch turns but stay on same question
        switchTurn();
        // Re-emit UI update to show it's the other player's turn
        const Question &currentQuestion = questions[currentQuestionIndex];
        emit updateUI(currentPlayer, player1Score, player2Score, currentQuestion.title, currentDescription);
    }
}

void MultiplayerGame::switchTurn()
{
    currentPlayer = (currentPlayer == 1) ? 2 : 1;
}

int MultiplayerGame::getCurrentPlayer() const { return currentPlayer; }
int MultiplayerGame::getPlayer1Score() const { return player1Score; }
int MultiplayerGame::getPlayer2Score() const { return player2Score; }
QString MultiplayerGame::getCurrentPattern() const { return currentPattern; }
QString MultiplayerGame::getCurrentDescription() const { return currentDescription; }
bool MultiplayerGame::isGameOver() const { return gameEnded; }


