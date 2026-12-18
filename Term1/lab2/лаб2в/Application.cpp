#include "Application.h"
#include <iostream>
#include <stdexcept>
using namespace std;

bool Application::readArray(istream& input,
    Date* dates,
    const int size) const
{
    for (int i = 0; i < size; i++)
    {
        int day, month, year;

        if (!(input >> day >> month >> year) ||
            !(dates + i)->init(day, month, year))
        {
            return false;
        }
    }

    return true;
}

void Application::testDates(const Date& first,
    const Date& second) const
{
    cout << "Дата 1: ";
    first.print();

    cout << "\nДата 2: ";
    second.print();

    cout << "\nКількість днів між датами: "
        << first - second << endl;

    Date next = first;

    try
    {
        ++next;

        cout << "Дата 1 після переходу до наступного дня: ";

        next.print();

        cout << endl;

        if (next < second)
        {
            cout << "Змінена дата 1 передує даті 2." << endl;
        }
        else if (second < next)
        {
            cout << "Дата 2 передує зміненій даті 1." << endl;
        }
        else
        {
            cout << "Дати однакові." << endl;
        }
    }
    catch (const out_of_range& error)
    {
        cout << error.what() << endl;
    }
}

void Application::run() const
{
    ifstream file("data.txt");

    int size;

    if (!file || !(file >> size) ||
        size < 2 || size % 2 != 0)
    {
        cout << "Помилка відкриття файлу або розміру!" << endl;
        return;
    }

    Date* dates = new Date[size];

    if (readArray(file, dates, size))
    {
        for (int i = 0; i < size; i += 2)
        {
            cout << "\n=== Пара " << i / 2 + 1
                << " ===" << endl;

            testDates(*(dates + i), *(dates + i + 1));
        }
    }
    else
    {
        cout << "Некоректні дати!" << endl;
    }

    delete[] dates;
}