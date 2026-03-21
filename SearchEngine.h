#ifndef SEARCH_ENGINE_H
#define SEARCH_ENGINE_H

#include <string>
#include <vector>
#include "Logger.h"

using namespace std;

class SearchEngine
{

private:
    string basePath;

public:
    SearchEngine(const string &path);

    void setBasePath(const string &path);

    vector<string> searchInFiles(const string &word, Logger &logger);

    bool fileExists(const string &path);
    string getBasePath(); // change
};

#endif