#include "Application.h"
#include <iostream>
using namespace std;

bool Application::readArray(istream& input,
    RealNumberArray& numbers) const
{
    for (int i = 0; i < numbers.getSize(); i++)
    {
        if (!(input >> numbers.operator[](i)))
            return false;
    }

    return true;
}

void Application::printArray(const RealNumberArray& numbers) const
{
    for (int i = 0; i < numbers.getSize(); i++)
    {
        cout << numbers.operator[](i) << " ";
    }

    cout << endl;
}

void Application::testOperators(
    const RealNumberArray& numbers) const
{
    const RealNumber& a = numbers.operator[](0);
    const RealNumber& b = numbers.operator[](1);

    cout << boolalpha;

    cout << "a = " << a << ", b = " << b << endl;

    cout << "\n=== ПОРІВНЯННЯ ===" << endl;

    cout << "a == b: " << (a == b) << endl;
    cout << "a != b: " << (a != b) << endl;
    cout << "a < b: " << (a < b) << endl;
    cout << "a > b: " << (a > b) << endl;
    cout << "a <= b: " << (a <= b) << endl;
    cout << "a >= b: " << (a >= b) << endl;
    cout << "a == a: " << (a == a) << endl;

    cout << "\n=== АРИФМЕТИЧНІ ОПЕРАЦІЇ ===" << endl;

    cout << "a + b: " << a + b << endl;
    cout << "a - b: " << a - b << endl;
    cout << "a * b: " << a * b << endl;

    if (b != RealNumber(0))
        cout << "a / b: " << a / b << endl;
    else
        cout << "Ділення на нуль неможливе!" << endl;

    cout << "\n=== ПРИСВОЄННЯ ===" << endl;

    RealNumber result;

    result = a;

    cout << "result = a: " << result << endl;

    cout << "\n=== ІНКРЕМЕНТ ТА ДЕКРЕМЕНТ ===" << endl;

    cout << "++result: " << ++result << endl;

    cout << "result++: " << result++ << endl;
    cout << "Після result++: " << result << endl;

    cout << "--result: " << --result << endl;

    cout << "result--: " << result-- << endl;
    cout << "Після result--: " << result << endl;

    cout << "Існуючих об'єктів (з result): "
        << RealNumber::getCount() << endl;
}

void Application::testArray() const
{
    ifstream file("data.txt");

    int size;

    if (!file || !(file >> size) || size < 2)
    {
        cout << "Помилка відкриття файлу або розміру!" << endl;
        return;
    }

    RealNumberArray numbers(size);

    if (!readArray(file, numbers))
    {
        cout << "Помилка зчитування чисел!" << endl;
        return;
    }

    cout << "Масив: ";
    printArray(numbers);

    cout << "Існуючих об'єктів: "
        << RealNumber::getCount() << endl;

    testOperators(numbers);

    cout << "\n=== МАСИВ ===" << endl;

    cout << "Перший елемент через operator[]: "
        << numbers.operator[](0) << endl;

    cout << "Максимум: " << numbers.findMax() << endl;
    cout << "Мінімум: " << numbers.findMin() << endl;
    cout << "Середнє: " << numbers.average() << endl;

    cout << "Існуючих об'єктів (масив): "
        << RealNumber::getCount() << endl;
}

void Application::run() const
{
    cout << "До створення: "
        << RealNumber::getCount() << endl;

    testArray();

    cout << "Після видалення: "
        << RealNumber::getCount() << endl;
}