/**
 * @file multiplayergame.cpp
 * @brief Implementation of the MultiplayerGame class for KeyQuest
 * @author Alan Cruz
 * @details This file implements the multiplayer game functionality for KeyQuest,
 *          handling game logic, scoring, and turn-based gameplay between two players.
 */

#include "multiplayergame.h"
#include <QRandomGenerator>
#include <QtCore/QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonValue>
#include <algorithm>

/**
 * @brief Constructor for MultiplayerGame
 * @param parent Pointer to the parent QObject
 * @param topicID The ID of the topic to load questions for
 * @details Initializes the multiplayer game with the specified topic, loads questions,
 *          and prepares for the first round. Initializes game state variables including
 *          player scores and turn tracking.
 */
MultiplayerGame::MultiplayerGame(QObject *parent, int topicID)
    : QObject(parent)
    , currentPlayer(1)
    , player1Score(0)
    , player2Score(0)
    , currentQuestionIndex(0)
    , gameEnded(false)
{
    loadQuestions(topicID);
    
    if (questions.isEmpty()) {
        gameEnded = true;
        return;
    }
    
    shuffleQuestions();
    startNewRound();
}

/**
 * @brief Destructor for MultiplayerGame
 */
MultiplayerGame::~MultiplayerGame()
{
}

/**
 * @brief Loads questions from the question bank for a specific topic
 * @param topicID The ID of the topic to load questions for
 * @details Reads questions from a JSON file, processes them to add octave information
 *          to notes, and stores them in the questions list.
 */
void MultiplayerGame::loadQuestions(int topicID)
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
                
                questions.append(question);
            }
            break;
        }
    }

    if (!topicFound) {
        return;
    }
}

/**
 * @brief Randomizes the order of questions
 * @details Uses the Fisher-Yates shuffle algorithm to randomize the questions array.
 */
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

/**
 * @brief Starts a new round of the game
 * @details Updates the current question, pattern, and description, and emits
 *          signals to update the UI. Ends the game if no more questions are available.
 */
void MultiplayerGame::startNewRound()
{
    if (questions.isEmpty()) {
        gameEnded = true;
        emit gameOver(player1Score, player2Score);
        return;
    }

    if (currentQuestionIndex >= questions.size()) {
        gameEnded = true;
        emit gameOver(player1Score, player2Score);
        return;
    }

    const Question &currentQuestion = questions[currentQuestionIndex];
    currentPattern = currentQuestion.expectedInput;
    currentDescription = currentQuestion.description;

    emit updateUI(currentPlayer, player1Score, player2Score, currentQuestion.title, currentDescription);
}

/**
 * @brief Compares two chords for equality
 * @param chord1 First chord to compare
 * @param chord2 Second chord to compare
 * @return true if the chords contain the same notes (order independent), false otherwise
 */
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

/**
 * @brief Processes a player's attempt to answer the current question
 * @param attempt The player's input attempt
 * @details Evaluates the attempt, updates the score for the current player,
 *          switches turns, and emits appropriate signals for UI updates.
 */
bool MultiplayerGame::playerAttempt(const QString& attempt)
{
    if (currentQuestionIndex >= questions.size()) {
        return false;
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

    // Emit visual feedback signal before any game state changes
    emit highlightKeys(isCorrect);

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

    return isCorrect;
}

/**
 * @brief Gets the current player's turn number
 * @return The current player number (1 or 2)
 */
int MultiplayerGame::getCurrentPlayer() const { return currentPlayer; }

/**
 * @brief Gets player 1's current score
 * @return Player 1's score
 */
int MultiplayerGame::getPlayer1Score() const { return player1Score; }

/**
 * @brief Gets player 2's current score
 * @return Player 2's score
 */
int MultiplayerGame::getPlayer2Score() const { return player2Score; }

/**
 * @brief Gets the current pattern to be played
 * @return The current pattern as a string
 */
QString MultiplayerGame::getCurrentPattern() const { return currentPattern; }

/**
 * @brief Gets the current question's description
 * @return The current question's description
 */
QString MultiplayerGame::getCurrentDescription() const { return currentDescription; }

/**
 * @brief Checks if the game has ended
 * @return true if the game has ended, false otherwise
 */
bool MultiplayerGame::isGameOver() const { return gameEnded; }


