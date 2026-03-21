#include "ConsoleUI.h"
#include <iostream>
#include "DirectoryScanner.h"

using namespace std;

string getLogLevelString(LogLevel level)
{
    switch (level)
    {
    case DEBUG:
        return "DEBUG";
    case INFO:
        return "INFO";
    case WARNING:
        return "WARNING";
    case FATAL:
        return "FATAL";
    default:
        return "UNKNOWN";
    }
}

ConsoleUI::ConsoleUI(const string &basePath) : engine(basePath)
{
    logger.log(INFO, "Program started"); // log
}

void ConsoleUI::start()
{

    int choice;

    while (true)
    {
        logger.log(DEBUG, "Displaying main menu"); // log
        cout << "\n\n******************************************\n";
        cout << "Current Directory: " << engine.getBasePath() << endl;
        cout << "Current Log Level: "<< getLogLevelString(logger.getLevel()) << endl;
        cout << "******************************************";
        cout << "\n------ Local Search Engine ------\n";
        cout << "1. Search word in files\n";
        cout << "2. Open file by path\n";
        cout << "3. Change base folder\n";
        cout << "4. Change log level\n"; // chnge
        cout << "5. Exit\n";
        cout << "Choice: ";

        cin >> choice;

        logger.log(INFO, "User selected option: " + to_string(choice)); // log

        switch (choice)
        {
        case 1:
        {

            string word;

            cout << "Enter search word: ";
            cin >> word;

            auto results = engine.searchInFiles(word, logger);

            if (results.empty())
            {
                logger.log(WARNING, "No files found containing word: " + word); // log

                cout << "No files found.\n";
            }
            else
            {

                for (int i = 0; i < results.size(); i++)
                {
                    cout << i + 1 << ". " << results[i] << endl;
                }

                int openChoice;

                cout << "Open file (0 to cancel): ";
                cin >> openChoice;

                if (openChoice > 0 && openChoice <= results.size())
                {
                    reader.displayFile(results[openChoice - 1], logger);
                }
                else if (openChoice > 0 && openChoice > results.size())
                {
                    cout << "Invalid Input try again, as their are only " << results.size() << " files, so the option can't be more than that.";
                }
            }

            break;
        }

        case 2:
        {

            string path;

            cout << "Enter file path: ";
            cin >> path;

            reader.displayFile(path, logger);

            break;
        }

        case 3:
        {
            string newPath;

            cout << "Enter new base folder: ";
            cin >> newPath;

            // change
            if (DirectoryScanner::isValidDirectory(newPath))
            {
                engine.setBasePath(newPath);
                cout << "Base path changed to:" << newPath << " Successfully\n";
                logger.log(INFO, "Base path changed to: " + newPath);
            }
            else
            {
                cout << "Directory not found\n";
                logger.log(WARNING, "Invalid directory: " + newPath);
            }

            break;
        }
        case 4:
        {
            int level;

            cout << "\nSelect Log Level\n";
            cout << "1 DEBUG\n";
            cout << "2 INFO\n";
            cout << "3 WARNING\n";
            cout << "4 FATAL\n";
            cout << "Choice: ";

            cin >> level;

            switch (level)
            {
            case 1:
                logger.log(INFO, "Log level changed to DEBUG");
                logger.setLevel(DEBUG);
                cout << "Log level set to DEBUG\n";
                break;

            case 2:
                logger.log(INFO, "Log level changed to INFO");
                logger.setLevel(INFO);
                cout << "Log level set to INFO\n";
                break;

            case 3:
                logger.log(INFO, "Log level changed to WARNING");
                logger.setLevel(WARNING);
                cout << "Log level set to WARNING\n";
                break;

            case 4:
                logger.log(INFO, "Log level changed to FATAL");
                logger.setLevel(FATAL);
                cout << "Log level set to FATAL\n";
                break;

            default:
                cout << "Invalid level\n";
                logger.log(WARNING, "Invalid log level selected");
            }

            break;
        }

        case 5:
            cout << "Exiting program...\n";
            logger.log(INFO, "Program exiting normally"); // log

            return;

        default:
            logger.log(WARNING, "Invalid menu option selected"); // log

            cout << "Invalid option. Please try again.\n";
        }
    }
}