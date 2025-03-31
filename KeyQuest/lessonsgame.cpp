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
#include <QDebug>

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
        qDebug() << "Failed to open questionBank.json";
        return;
    }

    QByteArray data = file.readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject()) {
        qDebug() << "JSON document is not an object";
        return;
    }

    QJsonObject root = doc.object();
    if (!root.contains("topics")) {
        qDebug() << "JSON does not contain 'topics' array";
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
            qDebug() << "Found topic ID" << topicID << "with" << questionArray.size() << "questions";

            for (const QJsonValue &questionVal : questionArray) {
                QJsonObject q = questionVal.toObject();
                QuestionLesson question;
                question.questionID = q["questionID"].toInt();
                question.title = q["Title"].toString();
                question.description = q["Description"].toString();

                // Get the original expected input
                QString input = q["ExpectedInput"].toString();
                qDebug() << "Original expected input for question" << question.questionID << ":" << input;

                // Handle the expected input based on whether it's a single note or multiple notes
                if (input.contains("-")) {
                    // For chords or sequences, add octave to each note
                    QStringList notes = input.split("-");
                    QStringList notesWithOctave;
                    for (const QString &note : notes) {
                        // Check if note already has an octave number
                        if (note.length() > 1 && note.at(note.length()-1).isDigit()) {
                            notesWithOctave.append(note); // Keep as is
                        } else {
                            notesWithOctave.append(note + "4"); // Add octave 4
                        }
                    }
                    question.expectedInput = notesWithOctave.join("-");
                } else {
                    // For single notes, check if it already has an octave
                    if (input.length() > 1 && input.at(input.length()-1).isDigit()) {
                        question.expectedInput = input; // Keep as is
                    } else {
                        question.expectedInput = input + "4"; // Add octave 4
                    }
                }
                
                qDebug() << "Processed expected input for question" << question.questionID << ":" << question.expectedInput;
                questions.append(question);
            }
            break;
        }
    }

    if (!topicFound) {
        qDebug() << "Topic ID" << topicID << "not found";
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
    
    // Normalize both sets of notes (sort them and remove octave numbers)
    QStringList normalizedNotes1;
    QStringList normalizedNotes2;
    
    for (const QString& note : notes1) {
        QString normalizedNote = note;
        // Remove octave number if present
        if (normalizedNote.length() > 1 && normalizedNote.at(normalizedNote.length()-1).isDigit()) {
            normalizedNote.chop(1);
        }
        normalizedNotes1.append(normalizedNote);
    }
    
    for (const QString& note : notes2) {
        QString normalizedNote = note;
        // Remove octave number if present
        if (normalizedNote.length() > 1 && normalizedNote.at(normalizedNote.length()-1).isDigit()) {
            normalizedNote.chop(1);
        }
        normalizedNotes2.append(normalizedNote);
    }
    
    // Sort the notes to make the comparison order-independent
    normalizedNotes1.sort();
    normalizedNotes2.sort();
    
    // Debug output to help diagnose issues
    qDebug() << "Comparing chords:";
    qDebug() << "Original chord1:" << chord1 << "normalized to:" << normalizedNotes1.join("-");
    qDebug() << "Original chord2:" << chord2 << "normalized to:" << normalizedNotes2.join("-");
    
    // Compare the normalized note lists
    return normalizedNotes1 == normalizedNotes2;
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
        // For single notes, normalize before comparison
        QString normalizedAttempt = attempt;
        QString normalizedExpected = currentQuestion.expectedInput;
        
        // Remove octave numbers if present
        if (normalizedAttempt.length() > 1 && normalizedAttempt.at(normalizedAttempt.length()-1).isDigit()) {
            normalizedAttempt.chop(1);
        }
        if (normalizedExpected.length() > 1 && normalizedExpected.at(normalizedExpected.length()-1).isDigit()) {
            normalizedExpected.chop(1);
        }
        
        // Debug output
        qDebug() << "Comparing single notes:";
        qDebug() << "Original attempt:" << attempt << "normalized to:" << normalizedAttempt;
        qDebug() << "Original expected:" << currentQuestion.expectedInput << "normalized to:" << normalizedExpected;
        
        isCorrect = (normalizedAttempt == normalizedExpected);
    }

    // Emit visual feedback signal before any game state changes
    emit highlightKeys(isCorrect);
    
    if (isCorrect) {
        playerScore += 10;
        correctAnswers++;
        accuracy = getAccuracy();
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


