#include "datamanager.h"

/*!
 * \brief The constructor of the DataManager object.
 */
DataManager::DataManager(std::string filePath)
{
    this->filePath = filePath;
}

/*!
 * \brief The destructor of the DataManager object.
 * Saves all locally-stored information to the save file associated with the DataManager.
 */
DataManager::~DataManager()
{
    saveAllToFile();
}

/*!
 * \brief Writes all locally-saved information contained in the DataManager to the specified save file.
 */
void DataManager::saveAllToFile()
{
    std::ofstream saveFile(filePath);

    saveFile << "colourblindModeSelection," << colourblindModeSelection << std::endl;
    saveFile << "isAlternateSymbolsEnabled," << isAlternateSymbolsEnabled;

    saveFile.close();
}

/*!
 * \brief Reads all saved information from the specified save file and loads them into the member variables of the DataManager.
 */
void DataManager::loadAllFromFile()
{
    std::ifstream saveFile(filePath);

    std::string lineData;

    const std::string delimiter = ",";

    std::string dataToken;

    // A counter used to track which row the function has read up to.
    unsigned int currentRow = 0;

    // NOTE: adjust the maximum value to reflect the total number of variables in the DataManager.
    // TODO: add more cases for the statistic variables, as well as any additional settings. Change the case numbering if necessary.
    while (std::getline(saveFile, lineData))
    {
        // DEBUG - checking what line has been read from the saveFile.
        std::cout << lineData << std::endl;

        // Parsing the line read from the file to obtain the necessary data.
        dataToken = lineData.substr(lineData.find(delimiter, lineData.length()));

        switch(currentRow)
        {
            // Loading colourblindModeSelection.
            case 0:
            colourblindModeSelection = std::atoi(dataToken.c_str());
                break;
            // Loading isAlternateSymbolsEnabled.
            case 1:
                (dataToken == "true") ? isAlternateSymbolsEnabled = true : isAlternateSymbolsEnabled = false;
                break;
            // Does nothing, in the case that the file attempt to read more values than expected.
            default:
                break;
        }

        currentRow++;
    }

    saveFile.close();
}

/*!
 * \brief Saves the user's selections in the 'Settings' page to the member variables of the DataManager.
 * This is activated when the user clicks the 'Save' button in the 'Settings' page.
 */
void DataManager::saveOptions()
{

}

/*!
 * \brief Sets all local statistic variables back to their default values.
 */
void DataManager::resetStatistics()
{

}

/*!
 * \brief Sets all local option variables back to their default values.
 */
void DataManager::resetOptions()
{
    colourblindModeSelection = 0;
    isAlternateSymbolsEnabled = false;
}

/*!
 * \brief Returns the locally-saved value of the colourblindModeSelection variable.
 * \return The index of the drop-down menu in the 'Settings' page, which corresponds to an option (e.g. 0 = disabled).
 */
unsigned int DataManager::getColourblindMode()
{
    return colourblindModeSelection;
}

/*!
 * \brief Returns the locally-saved value of the isAlternateSymbolsEnabled variable.
 * \return True if the isAlternativeSymbolsEnabled checkbox is enabled in the 'Settings' page, false otherwise.
 */
bool DataManager::getAlternateSymbolsEnabled()
{
    return isAlternateSymbolsEnabled;
}
