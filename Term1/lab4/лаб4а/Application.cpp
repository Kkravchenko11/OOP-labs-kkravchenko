#include "Application.h"
#include <iostream>
using namespace std;

bool Application::showFile(const char* const fileName) const
{
    ifstream file(fileName);

    if (!file)
        return false;

    char symbol;

    while (file.get(symbol))
    {
        cout << symbol;
    }

    return file.eof();
}

void Application::process(istream& input, const bool interactive) const
{
    int size;

    if (interactive)
        cout << "Введіть розмір масиву: ";

    if (!(input >> size) || size <= 0)
    {
        cout << "Некоректний розмір масиву!" << endl;
        return;
    }

    NumberArray numbers(size);

    if (interactive)
        cout << "Введіть " << size << " цілих чисел: ";

    if (!numbers.read(input))
    {
        cout << "Помилка зчитування чисел!" << endl;
        return;
    }

    ofstream output("results.txt");

    output << "Масив: ";
    numbers.write(output);

    output.close();

    if (!output)
    {
        cout << "Помилка запису!" << endl;
        return;
    }

    cout << "Початковий вміст файлу:" << endl;

    if (!showFile("results.txt"))
    {
        cout << "Помилка читання!" << endl;
        return;
    }

    const long long result = numbers.sum();

    output.open("results.txt", ios::app);

    output << "Сума: " << result << endl;

    output.close();

    if (!output)
    {
        cout << "Помилка дозапису!" << endl;
        return;
    }

    cout << "\nНовий вміст файлу:" << endl;

    if (!showFile("results.txt"))
        cout << "Помилка читання!" << endl;
}

void Application::run() const
{
    int choice;

    cout << "1 - Введення з клавіатури" << endl;
    cout << "2 - Дані з data.txt" << endl;
    cout << "Ваш вибір: ";

    if (!(cin >> choice))
        return;

    if (choice == 1)
    {
        process(cin, true);
    }
    else if (choice == 2)
    {
        ifstream file("data.txt");

        if (!file)
            cout << "Помилка відкриття файлу!" << endl;
        else
            process(file, false);
    }
    else
    {
        cout << "Некоректний вибір!" << endl;
    }
}