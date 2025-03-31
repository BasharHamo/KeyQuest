#include <iostream>
#include <map>
#include <vector>
#include <QFile>
#include <QString>
#include <QTextStream>
#include <QFileInfo>
#include "adaptivequiz.h"
#include "datamanager.h"
#include "questionloader.h"
#include "quizreport.h"
#include "loaddatamanager.h"


int main() {
    // 1. Load the question bank from JSON
    std::map<int, Question> questionBank = loadQuestionsFromFile("QuestionBank.json");

    // 2. Check if Q-table exists using LoadDataManager
    bool isNewUser = LoadDataManager::instance()->isNewUser();
    State userState;
    std::map<State, std::map<int, float>> qTable;

    // 3. check if user is new or not
    if (isNewUser) {
        //  Ask for user input
        int notes, chords, scales;
        std::cout << "Enter your skill level for Notes (0-2): ";
        std::cin >> notes;
        std::cout << "Enter your skill level for Chords (0-2): ";
        std::cin >> chords;
        std::cout << "Enter your skill level for Scales (0-2): ";
        std::cin >> scales;
        userState = {notes, chords, scales};
        
        // Save initial state
        LoadDataManager::instance()->saveUserState(userState);
        LoadDataManager::instance()->setNewUser(false);
    } else {
        // Load last known state
        userState = LoadDataManager::instance()->getUserState();
    }

    // Load or create Q-table
    qTable = LoadDataManager::instance()->getQTable();

    // 4. create quiz object
    AdaptiveQuiz quiz(questionBank, qTable, userState);

    // 5. Run the quiz loop (10 questions)
    for (int i = 0; i < 10; ++i) {
        int questionID = quiz.getNextAction();
        Question question = quiz.getQuestion(questionID);

        std::cout << "\n Question Title: " << question.getTitle().toStdString() << "\n";
        std::cout << "\n Question Description: " << question.getDescription().toStdString() << "\n";
        std::cout << " Enter your answer (e.g. notes played): ";
        std::string userInputStd;
        std::cin >> userInputStd;
        QString userInput = QString::fromStdString(userInputStd);

        bool correct = (userInput == question.getExpectedInput());
        if (correct) {
            std::cout << " Correct!\n";
        } else {
            std::cout << " Incorrect.\n";
        }

        quiz.evaluateResponse(questionID, correct);
    }

    // 6. Save the updated Q-table
    LoadDataManager::instance()->saveQTable(quiz.getQTable());
    LoadDataManager::instance()->saveUserState(userState);
    
    // 7. Save quiz report to a separate file (not in the main data.json)
    QuizReport report(
        quiz.getScore(),
        quiz.getAccuracy(),
        quiz.getTotalQuestions(),
        quiz.getCorrectAnswers(),
        quiz.getHistory()
    );

    DataManager::saveQuizReport("quiz_report.json", report);

    // 8. Show performance summary
    QuizReport previous = DataManager::loadQuizReport("quiz_report.json");
    std::cout << "\n Quiz Summary:\n";
    std::cout << "Score: " << report.getScore() << "\n";
    std::cout << "Accuracy: " << report.getAccuracy() << "%\n";
    std::cout << "Total Questions: " << report.getTotalQuestions() << "\n";
    std::cout << "Correct Answers: " << report.getCorrectAnswers() << "\n";

    std::cout << "\n Questions Answered:\n";
    for (const auto& [state, qid, desc, correct] : report.getHistory()) {
        std::cout << "- " << desc.toStdString() << " | " << (correct ? "Correct" : " Incorrect") << "\n";
    }

    std::cout << "\n Quiz complete. Your progress has been saved.\n";
    return 0;
}
