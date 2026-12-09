#include <iostream>
#ifdef _WIN32
#include <Windows.h>
#endif
#include "Application.h"
using namespace std;

int main()
{
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    Application app;
    app.run();

    return 0;
}