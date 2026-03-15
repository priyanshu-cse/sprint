#include "ConsoleUI.h"
#include <iostream>


using namespace std;

int main(int argc, char *argv[])
{

    
    string basePath = ".";

    if (argc > 1)
    {
        basePath = argv[1];
    }

    ConsoleUI ui(basePath);

    ui.start();

    return 0;
}