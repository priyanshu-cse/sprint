#ifndef LOGGER_H
#define LOGGER_H

#include <string>
using namespace std;

enum LogLevel
{
    DEBUG = 0,
    INFO,
    WARNING,
    FATAL
};

class Logger
{
private:
    LogLevel currentLevel;

public:
    Logger();
    void setLevel(LogLevel level);
    void log(LogLevel level, const string &message);
    LogLevel getLevel();
};

#endif