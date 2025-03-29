#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

/*!
 * \brief The DataManager class handles the implementation of persistent statistics and settings information storage for the user(s) of KeyQuest.
 * The DataManager holds locally-saved while the application is in use, and saves that information to file when it is closed.
 */
class DataManager
{
private:
    // The path to the file that the DataManager will save information to.
    std::string filePath;

    /* Program statistics. */
    // NOTE: place whatever statistic variables under here, Bashar.


    /* Program settings. */
    unsigned int colourblindModeSelection = 0;  // 0 = disabled, _
    bool isAlternateSymbolsEnabled = false;
public:
    DataManager(std::string filePath);
    ~DataManager();

    // This/these methods handle the saving of user statistics after they perform tasks, such as having a lesson or playing a multiplayer game.
    // NOTE: place whatever methods you need under here, Bashar.

    // This method handles the saving of options when the user clicks the 'Save' button on the Settings page.
    void saveOptions();

    /* These methods handle the saving and loading of user statistics/options to a specified save file. */
    /* These should be called when the player closes or opens the application, respectively. */
    void saveAllToFile();
    void loadAllFromFile();

    /* These methods handle the resetting of the locally-saved values, when the user clicks the 'Reset' button(s). */
    void resetStatistics();
    void resetOptions();

    /* The functions retrieve the values for each attribute saved to the DataManager, so they may be displayed on the 'Statistics'/'Settings' page. */
    unsigned int getColourblindMode();
    bool getAlternateSymbolsEnabled();
};
