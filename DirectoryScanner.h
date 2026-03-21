#ifndef DIRECTORY_SCANNER_H
#define DIRECTORY_SCANNER_H

#include <vector>
#include <string>
#include "Logger.h"

using namespace std;

class DirectoryScanner
{
public:
    vector<string> scanDirectory(const string &path, Logger &logger);
    static bool isValidDirectory(const string &path);
};

#endif