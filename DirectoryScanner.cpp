#include "DirectoryScanner.h"
#include <dirent.h>
#include <sys/stat.h>

using namespace std;

vector<string> DirectoryScanner::scanDirectory(const string &path, Logger &logger)
{

    vector<string> files;
    logger.log(DEBUG, "Scanning directory: " + path); // log

    DIR *dir = opendir(path.c_str());

    if (!dir)
    {
        logger.log(FATAL, "Cannot open directory: " + path); // log
        return files;
    }
    struct dirent *entry;

    while ((entry = readdir(dir)) != NULL)
    {

        string name = entry->d_name;

        if (name == "." || name == "..")
            continue;

        string fullPath = path + "/" + name;

        struct stat st;

        stat(fullPath.c_str(), &st);

        if (S_ISDIR(st.st_mode))
        {
            logger.log(DEBUG, "Entering subdirectory: " + fullPath); // log
            auto subFiles = scanDirectory(fullPath, logger);
            files.insert(files.end(), subFiles.begin(), subFiles.end());
        }
        else
        {
            logger.log(DEBUG, "File discovered: " + fullPath); // log
            files.push_back(fullPath);
        }
    }

    closedir(dir);

    return files;
}

bool DirectoryScanner::isValidDirectory(const string &path)
{
    struct stat st;
    return (stat(path.c_str(), &st) == 0 && S_ISDIR(st.st_mode));
}