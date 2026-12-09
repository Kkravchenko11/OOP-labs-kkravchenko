#include "Application.h"
#include <iostream>
using namespace std;

System* Application::readArray(ifstream& file, const int size) const
{
    System* systems = new System[size];

    for (int i = 0; i < size; i++)
    {
        bool c1, c2, c3;

        if (!(file >> c1 >> c2 >> c3))
        {
            delete[] systems;
            return nullptr;
        }

        *(systems + i) = System(c1, c2, c3);
    }

    return systems;
}

void Application::printArray(const System* systems, const int size) const
{
    for (int i = 0; i < size; i++)
    {
        cout << "Система " << i + 1 << ":" << endl;
        (systems + i)->print();
        cout << endl;
    }
}

void Application::testOperators(System* systems, const int size) const
{
    cout << "=== ПЕРЕВІРКА ЛОГІЧНИХ ОПЕРАТОРІВ ===" << endl;

    for (int i = 0; i < size - 1; i++)
    {
        cout << "Система " << i + 1 << " && Система " << i + 2
            << ": " << (*(systems + i) && *(systems + i + 1)) << endl;

        cout << "Система " << i + 1 << " || Система " << i + 2
            << ": " << (*(systems + i) || *(systems + i + 1)) << endl;
    }

    for (int i = 0; i < size; i++)
    {
        cout << "!Система " << i + 1 << " (умова 3): "
            << !(*(systems + i)) << endl;
    }

    cout << "\n=== СТАН ПІСЛЯ ІНВЕРСІЇ ===" << endl;
    printArray(systems, size);
}

void Application::run() const
{
    ifstream file("data.txt");

    if (!file.is_open())
    {
        cout << "Помилка відкриття файлу!" << endl;
        return;
    }

    int size;

    if (!(file >> size) || size < 2)
    {
        cout << "Некоректний розмір масиву!" << endl;
        return;
    }

    System* systems = readArray(file, size);

    if (systems == nullptr)
    {
        cout << "Помилка зчитування умов (потрібні 0 або 1)!" << endl;
        return;
    }

    file.close();

    cout << boolalpha;

    cout << "=== ПОЧАТКОВИЙ СТАН ===" << endl;
    printArray(systems, size);

    testOperators(systems, size);

    delete[] systems;
}