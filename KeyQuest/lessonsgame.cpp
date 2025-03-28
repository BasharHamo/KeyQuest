/**
 * @file lessonsgame.cpp
 * @brief Implementation of the Lessonsgame class for KeyQuest
 * @author Alan Cruz
 * @details This file implements the game logic for the lessons section of KeyQuest,
 *          handling question loading, game progression, scoring, and player interactions.
 */

#include "lessonsgame.h"

#include <QRandomGenerator>
#include <QtCore/QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonValue>

/**
 * @brief Constructor for Lessonsgame
 * @param parent Pointer to the parent QObject
 * @param topicID The ID of the topic to load questions for
 * @details Initializes the game with the specified topic, loads questions,
 *          and prepares for the first round. Initializes game state variables
 *          including score, question index, and accuracy tracking.
 */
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

/**
 * @brief Destructor for Lessonsgame
 */
Lessonsgame::~Lessonsgame()
{
}

/**
 * @brief Loads questions from the question bank for a specific topic
 * @param topicID The ID of the topic to load questions for
 * @details Reads questions from a JSON file, processes them to add octave information
 *          to notes, and stores them in the questions list.
 */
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

/**
 * @brief Randomizes the order of questions
 * @details Uses the Fisher-Yates shuffle algorithm to randomize the questions array.
 */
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

/**
 * @brief Starts a new round of the game
 * @details Updates the current question, pattern, and description, and emits
 *          signals to update the UI. Ends the game if no more questions are available.
 */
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

/**
 * @brief Advances to the next question
 * @details Increments the question index and either starts a new round or ends the game.
 */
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

/**
 * @brief Compares two chords for equality
 * @param chord1 First chord to compare
 * @param chord2 Second chord to compare
 * @return true if the chords contain the same notes (order independent), false otherwise
 */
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

/**
 * @brief Processes a player's attempt to answer the current question
 * @param attempt The player's input attempt
 * @details Evaluates the attempt, updates the score and accuracy, and moves to the next question.
 */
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

    // Emit visual feedback signal before any game state changes
    emit highlightKeys(isCorrect);
    // Emit visual feedback signal before any game state changes
    
    if (isCorrect) {
        playerScore += 10;
        correctAnswers++;
        accuracy =getAccuracy();
    }

    accuracy = getAccuracy();

    // Move to next question regardless of correctness
    moveToNextQuestion();
}

/**
 * @brief Gets the current player's score
 * @return The player's current score
 */
int Lessonsgame::getPlayerScore() const {return playerScore; }

/**
 * @brief Gets the current pattern to be played
 * @return The current pattern as a string
 */
QString Lessonsgame::getCurrentPattern() const { return currentPattern; }

/**
 * @brief Gets the current question's description
 * @return The current question's description
 */
QString Lessonsgame::getCurrentDescription() const { return currentDescription; }

/**
 * @brief Checks if the game has ended
 * @return true if the game has ended, false otherwise
 */
bool Lessonsgame::isGameOver() const { return gameEnded; }

/**
 * @brief Calculates the player's accuracy percentage
 * @return The accuracy percentage as a double
 */
double Lessonsgame::getAccuracy() const
{
    if (totalAttempts == 0) return 0.0;
    return (static_cast<double>(correctAnswers) / totalAttempts) * 100.0;
}



