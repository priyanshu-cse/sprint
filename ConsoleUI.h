#ifndef CONSOLE_UI_H
#define CONSOLE_UI_H

#include "SearchEngine.h"
#include "FileReader.h"
#include "Logger.h"
using namespace std;

class ConsoleUI {

private:
    SearchEngine engine;
    FileReader reader;
    Logger logger;
public:
    ConsoleUI(const string &basePath);

    void start();
};

#endif