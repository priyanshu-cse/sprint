#ifndef FILEREADER_H
#define FILEREADER_H

#include <string>
#include "Logger.h"

using namespace std;

class FileReader
{
public:
    void displayFile(const string &path, Logger &logger);
};

#endif