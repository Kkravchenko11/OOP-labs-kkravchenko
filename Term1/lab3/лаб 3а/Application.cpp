#include "Application.h"
#include <iostream>
using namespace std;

bool Application::readArray(ifstream& file, SOBAKA* dogs, SPANIEL* spaniels,
    DOG* bigDogs, const int size) const
{
    double weight, height;
    int age;
    string color;

    for (int i = 0; i < size; i++)
    {
        if (!(file >> weight >> age) || weight <= 0 || age < 0)
            return false;

        (dogs + i)->init(weight, age);
    }

    for (int i = 0; i < size; i++)
    {
        if (!(file >> weight >> age >> color) || weight <= 0 || age < 0)
            return false;

        (spaniels + i)->init(weight, age, color);
    }

    for (int i = 0; i < size; i++)
    {
        if (!(file >> weight >> age >> height) ||
            weight <= 0 || age < 0 || height <= 0)
            return false;

        (bigDogs + i)->init(weight, age, height);
    }

    return true;
}

void Application::printArray(const SOBAKA* dogs, const SPANIEL* spaniels,
    const DOG* bigDogs, const int size) const
{
    cout << "\n=== SOBAKA ===" << endl;

    for (int i = 0; i < size; i++)
    {
        cout << "Об'єкт " << i + 1 << ":" << endl;

        (dogs + i)->print();
        (dogs + i)->golos();
    }

    cout << "\n=== SPANIEL ===" << endl;

    for (int i = 0; i < size; i++)
    {
        cout << "Об'єкт " << i + 1 << ":" << endl;

        (spaniels + i)->print();
        (spaniels + i)->golos();
    }

    cout << "\n=== DOG ===" << endl;

    for (int i = 0; i < size; i++)
    {
        cout << "Об'єкт " << i + 1 << ":" << endl;

        (bigDogs + i)->print();
        (bigDogs + i)->golos();
    }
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

    if (!(file >> size) || size <= 0)
    {
        cout << "Некоректний розмір масиву!" << endl;
        return;
    }

    cout << "=== СТВОРЕННЯ ОБ'ЄКТІВ ===" << endl;

    SOBAKA* dogs = new SOBAKA[size];
    SPANIEL* spaniels = new SPANIEL[size];
    DOG* bigDogs = new DOG[size];

    if (readArray(file, dogs, spaniels, bigDogs, size))
        printArray(dogs, spaniels, bigDogs, size);
    else
        cout << "Помилка зчитування даних!" << endl;

    file.close();

    cout << "\n=== ВИДАЛЕННЯ ОБ'ЄКТІВ ===" << endl;

    delete[] bigDogs;
    delete[] spaniels;
    delete[] dogs;
}