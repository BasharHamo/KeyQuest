#include "testscoringsystem.h"

/*!
 * \brief Iterates over and checks all matching pairs of notes in the range of expected note values.
 * If done correctly, the total accuracy should be 100%.
 */
void TestScoringSystem::testCorrectNotes() {
    ScoringSystem ss;
    for (unsigned int note = 60; note < 72; note++) {
        QCOMPARE(ss.evaluate(note, note), 0);
        QCOMPARE(ss.getAccuracy(), 1.0f);
    }
}

/*!
 * \brief Iterates over and checks all non-matching pairs of notes in the range of expected values.
 * If done correctly, the total accuracy should be 0%.
 */
void TestScoringSystem::testIncorrectNotes() {
    ScoringSystem ss;
    for (unsigned int inputNote = 60; inputNote < 72; inputNote++) {
        for (unsigned int expectedNote = 60; expectedNote < 72; expectedNote++) {
            if (inputNote != expectedNote) {
                QCOMPARE(ss.evaluate(inputNote, expectedNote), 0);
                QCOMPARE(ss.getAccuracy(), 0.0f);
            }
        }
    }
}

/*!
 * \brief Tests the edge cases of the 'evaluate' function, and ensures that erroneous input is not counted by the Scoring System.
 */
void TestScoringSystem::testNonexistantNotes() {
    ScoringSystem ss;

    // Testing when the input note is beyond the expected range.
    QCOMPARE(ss.evaluate(59, 60), -1);
    QCOMPARE(ss.evaluate(73, 60), -1);

    // Testing when the expected note is beyond the expected range.
    QCOMPARE(ss.evaluate(60, 59), -1);
    QCOMPARE(ss.evaluate(60, 73), -1);

    // Testing when both the input and expected notes are beyond the expected range.
    QCOMPARE(ss.evaluate(59, 59), -1);
    QCOMPARE(ss.evaluate(73, 73), -1);
}

/*!
 * \brief Tests that the 'reset' function works as expected, given dummy data of all possible combinations of input/expected notes.
 */
void TestScoringSystem::testReset() {
    ScoringSystem ss;

    // Dummy data which simulates user key presses.
    for (unsigned int inputNote = 60; inputNote < 72; inputNote++) {
        for (unsigned int expectedNote = 60; expectedNote < 72; expectedNote++) {
            ss.evaluate(inputNote, expectedNote);
        }
    }

    ss.reset();

    QCOMPARE(ss.getAccuracy(), 0.0f);
    QCOMPARE(ss.getTotalKeyPresses(), 0);
    QCOMPARE(ss.getTotalCorrectKeyPresses(), 0);
}
