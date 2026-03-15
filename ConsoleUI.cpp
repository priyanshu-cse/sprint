#include "ConsoleUI.h"
#include <iostream>

using namespace std;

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

        cout << "\n------ Local Search Engine ------\n";
        cout << "1. Search word in files\n";
        cout << "2. Open file by path\n";
        cout << "3. Change base folder\n";
        cout << "4. Exit\n";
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

            cout << "Enter new folder path: ";
            cin >> newPath;

            engine.setBasePath(newPath);

            cout << "Base folder updated successfully.\n";

            logger.log(INFO, "Base path changed to: " + newPath); // log

            break;
        }

        case 4:
            cout << "Exiting program...\n";
            logger.log(INFO, "Program exiting normally"); // log

            return;

        default:
            logger.log(WARNING, "Invalid menu option selected"); // log
            
            cout << "Invalid option. Please try again.\n";
        }
    }
}