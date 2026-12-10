#include "Application.h"
#include <iostream>
using namespace std;

bool Application::readData(ifstream& file, Containers& containers,
    int& newValue) const
{
    int size, value;
    string name;
    double grade;

    if (!(file >> size) || size <= 0)
        return false;

    for (int i = 0; i < size; i++)
    {
        if (!(file >> value))
            return false;

        containers.addVector(value);
    }

    if (!(file >> newValue))
        return false;

    if (!(file >> size) || size <= 0)
        return false;

    for (int i = 0; i < size; i++)
    {
        if (!(file >> value))
            return false;

        containers.addList(value);
    }

    if (!(file >> size) || size <= 0)
        return false;

    for (int i = 0; i < size; i++)
    {
        if (!(file >> name >> grade))
            return false;

        containers.addStudent(name, grade);
    }

    return true;
}

void Application::printVector(const Containers& containers) const
{
    const vector<int>& numbers = containers.getVector();

    for (auto it = numbers.begin(); it != numbers.end(); it++)
    {
        cout << *it << " ";
    }

    cout << endl;
}

void Application::printList(const Containers& containers) const
{
    const list<int>& numbers = containers.getList();

    for (auto it = numbers.begin(); it != numbers.end(); it++)
    {
        cout << *it << " ";
    }

    cout << endl;
}

void Application::printStudents(const Containers& containers) const
{
    const map<string, double>& students = containers.getStudents();

    for (auto it = students.begin(); it != students.end(); it++)
    {
        cout << it->first << ": " << it->second << endl;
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

    Containers containers;
    int newValue;

    if (!readData(file, containers, newValue))
    {
        cout << "Помилка зчитування даних!" << endl;
        return;
    }

    file.close();

    cout << "=== ЗАВДАННЯ 1. VECTOR ===" << endl;

    cout << "Початковий вектор: ";
    printVector(containers);

    cout << "Значення для вставки: " << newValue << endl;

    containers.insertMiddle(newValue);

    cout << "Вектор після вставки: ";
    printVector(containers);

    cout << "\n=== ЗАВДАННЯ 2. LIST ===" << endl;

    cout << "Початковий список: ";
    printList(containers);

    containers.sortList();

    cout << "Відсортований список: ";
    printList(containers);

    cout << "\n=== ЗАВДАННЯ 3. MAP ===" << endl;

    cout << "Студенти та їхні оцінки:" << endl;
    printStudents(containers);

    auto maxStudent = containers.findMaxStudent();

    if (maxStudent != containers.getStudents().end())
    {
        cout << "\nСтудент з найвищою оцінкою:" << endl;
        cout << "Ім'я: " << maxStudent->first << endl;
        cout << "Оцінка: " << maxStudent->second << endl;
    }
}