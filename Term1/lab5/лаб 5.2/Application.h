#ifndef APPLICATION_H
#define APPLICATION_H

#include "Containers.h"
#include <fstream>
using namespace std;

class Application
{
private:
    bool readData(ifstream& file, Containers& containers,
        int& newValue) const;

    void printVector(const Containers& containers) const;
    void printList(const Containers& containers) const;
    void printStudents(const Containers& containers) const;

public:
    void run() const;
};

#endif