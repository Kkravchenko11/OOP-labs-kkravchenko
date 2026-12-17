#include "Application.h"
#include <iostream>
using namespace std;

void Application::testFile(const char* const inputName,
    const char* const binaryName) const
{
    ifstream input(inputName);

    BinaryFile binary;

    if (!input || !binary.create(input, binaryName))
    {
        cout << "Помилка створення бінарного файлу!" << endl;
        return;
    }

    cout << "До змін: ";

    if (!binary.print(cout, binaryName))
    {
        cout << "Помилка читання!" << endl;
        return;
    }

    if (!binary.change(binaryName))
    {
        cout << "Помилка зміни файлу!" << endl;
        return;
    }

    cout << "Після змін: ";

    if (!binary.print(cout, binaryName))
    {
        cout << "Помилка читання!" << endl;
    }
}

void Application::run() const
{
    cout << "=== Парне п'яте число ===" << endl;

    testFile("data.txt", "even.bin");

    cout << "\n=== Непарне п'яте число ===" << endl;

    testFile("data_odd.txt", "odd.bin");
}