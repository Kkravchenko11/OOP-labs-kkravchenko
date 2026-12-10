#include "Containers.h"
#include <vector>
#include <list>
#include <map>
#include <string>
using namespace std;

void Containers::addVector(const int value)
{
    numbers.push_back(value);
}

void Containers::addList(const int value)
{
    numberList.push_back(value);
}

void Containers::addStudent(const string& name, const double grade)
{
    students[name] = grade;
}

void Containers::insertMiddle(const int value)
{
    numbers.insert(numbers.begin() + numbers.size() / 2, value);
}

void Containers::sortList()
{
    numberList.sort();
}

map<string, double>::const_iterator Containers::findMaxStudent() const
{
    auto maxStudent = students.begin();

    for (auto it = students.begin(); it != students.end(); it++)
    {
        if (it->second > maxStudent->second)
        {
            maxStudent = it;
        }
    }

    return maxStudent;
}

const vector<int>& Containers::getVector() const
{
    return numbers;
}

const list<int>& Containers::getList() const
{
    return numberList;
}

const map<string, double>& Containers::getStudents() const
{
    return students;
}