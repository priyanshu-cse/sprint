#include "Logger.h"
#include <iostream>
#include <fstream>

using namespace std;

Logger::Logger()
{
    currentLevel = DEBUG;
}

void Logger::setLevel(LogLevel level)
{
    currentLevel = level;
}
LogLevel Logger::getLevel()
{
    return currentLevel;
}

void Logger::log(LogLevel level, const string &message)
{

    if (level < currentLevel)
        return;

    string levelStr;

    switch (level)
    {
    case DEBUG:
        levelStr = "DEBUG";
        break;
    case INFO:
        levelStr = "INFO";
        break;
    case WARNING:
        levelStr = "WARNING";
        break;
    case FATAL:
        levelStr = "FATAL";
        break;
    }

    ofstream logFile("rse.log", ios::app);

    string logMessage = "[" + levelStr + "] " + message;

    //cout << logMessage << endl;

    if (logFile.is_open())
    {
        logFile << logMessage << endl;
    }
}