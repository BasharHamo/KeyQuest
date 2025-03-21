/* Created by Liam Gerard Elliott.
 */
\
// Header guard.
#ifndef SCORINGSYSTEM_H
#define SCORINGSYSTEM_H

class ScoringSystem {
private:
    // The accuracy of the user for the current session. Initialized at 0%, since the player has not played any notes.
    float overallAccuracy = 0.0f;
    // The total number of key presses the user has done during the current session. Influences overall accuracy. Initialized at 0, since the player has not yet pressed any keys.
    unsigned int totalInputs = 0;
    // The total number of correct key presses the user has done so far during the current session. Influences overall accuray. Initialized at 0, since the player has not yet pressed any keys.
    unsigned int totalCorrectInputs = 0;

    // _.
    int expectedNote;
public:
    // The constructor for the Scoring System object type.
    ScoringSystem();

    // Checks if the user input the correct note. The overall accuracy of the session is updated based on the results.
    void checkExpectedInput(int userInput, int expectedInput);

    // Returns the accuracy of the user for the current session.
    float getAccuracy();

    // Randomly determines the next key that the user must press.
    void generateNextExpectedNode(unsigned int max, unsigned int min);
    // Returns the Scoring System's next expected note.
    int getExpectedNote();

    // Returns the number of stars given for the current accuracy rating.
    unsigned int determineStars();

    // Sets all Scoring System attributes back to their original values.
    void reset();

    // Saves the session data to the user's statisitcs file.
    // TODO: implement
    void saveSessionStats();

    // The destructor for the Scoring System object type.
    ~ScoringSystem();
};

#endif
