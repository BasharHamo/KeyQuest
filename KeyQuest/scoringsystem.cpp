/* Created by Liam Elliott.
 */

#include "scoringsystem.h"
#include <iostream>
#include <cstdlib>
#include <cmath>

// _.
ScoringSystem::ScoringSystem() {
}

void ScoringSystem::checkExpectedInput(int userInput, int expectedInput) {
    totalInputs++;

    // DEBUG
    std::cerr << "expected note was " << expectedNote << std::endl;

    // DEBUG
    std::cerr << "totalInputs = " << totalInputs << std::endl;

    if (userInput == expectedInput) totalCorrectInputs++;
    overallAccuracy = ((float)totalCorrectInputs / totalInputs) * 100;  // float cast is needed to prevent unintentional integer division rounding.

    // DEBUG
    std::cerr << "totalCorrectInputs = " << totalCorrectInputs << std::endl;

    // DEBUG
    std::cerr << "overallAccuracy is now " << overallAccuracy << std::endl;
}

// _.
float ScoringSystem::getAccuracy() {
    return overallAccuracy;
}

// Randomly chooses a value between the min and max values, inclusively.
void ScoringSystem::generateNextExpectedNode(unsigned int max, unsigned int min) {
    srand(time(0));
    expectedNote = min + (std::rand() % (max - min + 1));
}

// Returns the currently expected note the user must play.
int ScoringSystem::getExpectedNote() {
    return expectedNote;
}

// _.
unsigned int ScoringSystem::determineStars() {
    if (overallAccuracy == 1.0f) {
        return 5;
    } else if (overallAccuracy >= 0.8f && overallAccuracy < 1.0f) {
        return 4;
    } else if (overallAccuracy >= 0.6f && overallAccuracy < 0.8f) {
        return 3;
    } else if (overallAccuracy >= 0.4f && overallAccuracy < 0.6f) {
        return 2;
    } else if (overallAccuracy >= 0.2f && overallAccuracy < 0.4f) {
        return 1;
    } else {
        return 0;
    }
}

// Sets all Scoring System attributes back to their default values.
// Should be called whenever the user exits a lesson quiz, AFTER the session statistics have been saved.
void ScoringSystem::reset() {
    overallAccuracy = 0.0f;
    totalInputs = 0;
    totalCorrectInputs = 0;
}

// _.
ScoringSystem::~ScoringSystem() {
}
