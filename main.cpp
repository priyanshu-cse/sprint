#include "ConsoleUI.h"
#include <iostream>
#include "DirectoryScanner.h"

using namespace std;

int main(int argc, char *argv[])
{
    string basePath = ".";

    if (argc >= 2)
    {
        if (argc > 2)
        {
            cout << "Invalid Entry Too many arguments\n";
        }
        // change
        if (DirectoryScanner::isValidDirectory(argv[1]))
        {
            basePath = argv[1];
        }
        else
        {
            cout << "Invalid directory. Using current directory\n";
        }
    }

    ConsoleUI ui(basePath);

    ui.start();

    return 0;
}