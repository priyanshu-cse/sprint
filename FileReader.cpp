#include "FileReader.h"
#include <iostream>
#include <fstream>

using namespace std;

void FileReader::displayFile(const string &path, Logger &logger)
{
    logger.log(INFO, "Opening file for display: " + path); // log

    ifstream file(path);

    if (!file)
    {
        logger.log(WARNING, "File could not be opened: " + path); // log
        cout << "[ERROR] Cannot open file." << endl;
        return;
    }

    string line;
    int lineNumber = 1;

    while (getline(file, line))
    {
        cout << lineNumber++ << " : " << line << endl;
    }
    logger.log(INFO, "File displayed successfully: " + path); // log
}