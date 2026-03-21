#include "SearchEngine.h"
#include "DirectoryScanner.h"
#include <fstream>

using namespace std;

SearchEngine::SearchEngine(const string &path)
{
    basePath = path;
}

void SearchEngine::setBasePath(const string &path)
{
    basePath = path;
}

bool SearchEngine::fileExists(const string &path)
{

    ifstream file(path);
    return file.good();
}

string SearchEngine::getBasePath()
{
    return basePath;
}

vector<string> SearchEngine::searchInFiles(const string &word, Logger &logger)
{
    logger.log(INFO, "Search started for word: " + word);          // log
    logger.log(DEBUG, "Searching in base directory: " + basePath); // log

    DirectoryScanner scanner;

    vector<string> files = scanner.scanDirectory(basePath, logger);

    vector<string> matches;

    for (const auto &itFile : files)
    {
        logger.log(DEBUG, "Opening file: " + itFile); // log

        ifstream f(itFile);
        if (!f.is_open())
        {
            logger.log(WARNING, "Unable to open file: " + itFile); // log
            continue;
        }

        string line;

        while (getline(f, line))
        {

            if (line.find(word) != string::npos)
            {
                logger.log(INFO, "Match found in file: " + itFile); // log

                matches.push_back(itFile);
                break;
            }
        }
    }
    logger.log(INFO, "Search completed. Matches found: " + to_string(matches.size())); // log

    return matches;
}