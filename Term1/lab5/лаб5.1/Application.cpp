#include "Application.h"
#include <iostream>
using namespace std;

template <typename T>
Number<T>* Application::readArray(ifstream& file, const int size) const
{
    Number<T>* numbers = new Number<T>[size];
    for (int i = 0; i < size; i++)
    {
        T value;
        if (!(file >> value))
        {
            delete[] numbers;
            return nullptr;
        }
        *(numbers + i) = Number<T>(value);
    }
    return numbers;
}

template <typename T>
void Application::printArray(const Number<T>* numbers, const int size) const
{
    for (int i = 0; i < size; i++)
    {
        (numbers + i)->print();
        cout << " ";
    }
    cout << endl;
}

template <typename T>
void Application::testOperators(const Number<T>* numbers) const
{
    Number<T> result;
    cout << "Конструктор за замовчуванням: ";
    result.print();
    cout << "\nПерше число: ";
    numbers->print();
    cout << "\nДруге число: ";
    (numbers + 1)->print();
    result = *numbers + *(numbers + 1);
    cout << "\nРезультат додавання: ";
    result.print();
    result = *numbers;
    cout << "\nРезультат присвоєння: ";
    result.print();
    cout << endl;
}

void Application::run() const
{
    ifstream file("data.txt");
    if (!file.is_open())
    {
        cout << "Помилка відкриття файлу!" << endl;
        return;
    }
    int intSize, doubleSize;
    if (!(file >> intSize) || intSize < 2)
    {
        cout << "Некоректний розмір масиву!";
        return;
    }
    Number<int>* intNumbers = readArray<int>(file, intSize);
    if (intNumbers == nullptr)
    {
        cout << "Помилка зчитування цілих чисел!";
        return;
    }
    if (!(file >> doubleSize) || doubleSize < 2)
    {
        cout << "Некоректний розмір масиву!";
        delete[] intNumbers;
        return;
    }
    Number<double>* doubleNumbers = readArray<double>(file, doubleSize);
    if (doubleNumbers == nullptr)
    {
        cout << "Помилка зчитування дійсних чисел!";
        delete[] intNumbers;
        return;
    }
    file.close();
    cout << "=== ЦІЛІ ЧИСЛА ===" << endl;
    cout << "Масив: ";
    printArray(intNumbers, intSize);
    testOperators(intNumbers);
    cout << "\n=== ДІЙСНІ ЧИСЛА ===" << endl;
    cout << "Масив: ";
    printArray(doubleNumbers, doubleSize);
    testOperators(doubleNumbers);
    delete[] intNumbers;
    delete[] doubleNumbers;
}
