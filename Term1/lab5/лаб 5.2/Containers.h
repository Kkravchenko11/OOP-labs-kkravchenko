#ifndef CONTAINERS_H
#define CONTAINERS_H

#include <vector>
#include <list>
#include <map>
#include <string>
using namespace std;

class Containers
{
private:
    vector<int> numbers;
    list<int> numberList;
    map<string, double> students;

public:
    void addVector(const int value);
    void addList(const int value);
    void addStudent(const string& name, const double grade);

    void insertMiddle(const int value);
    void sortList();
    map<string, double>::const_iterator findMaxStudent() const;

    const vector<int>& getVector() const;
    const list<int>& getList() const;
    const map<string, double>& getStudents() const;
};

#endif