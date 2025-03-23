#include <QTest>
#include "scoringsystem.h"

/*!
 * \brief The TestScoringSystem class tests the ScoringSystem class to ensure that its operations work as expected.
 */
class TestScoringSystem : public QObject {
    Q_OBJECT

    private slots:
        /*!
        * \brief Iterates over and checks all matching pairs of notes in the range of expected note values.
        * If done correctly, the total accuracy should be 100%.
        */
        void testCorrectNotes();
        /*!
        * \brief Iterates over and checks all non-matching pairs of notes in the range of expected values.
        * If done correctly, the total accuracy should be 0%.
        */
        void testIncorrectNotes();
        /*!
        * \brief Tests the edge cases of the 'evaluate' function, and ensures that erroneous input is not counted by the Scoring System.
        */
        void testNonexistantNotes();
        /*!
        * \brief Tests that the 'reset' function works as expected, given dummy data of all possible combinations of input/expected notes.
        */
        void testReset();
};
