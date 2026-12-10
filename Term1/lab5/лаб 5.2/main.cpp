#include <iostream>
#include <Windows.h>
#include "Application.h"
using namespace std;

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    Application app;
    app.run();

    return 0;
}