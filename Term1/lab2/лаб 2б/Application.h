#ifndef APPLICATION_H
#define APPLICATION_H

#include "System.h"
#include <fstream>
using namespace std;

class Application
{
private:
    System* readArray(ifstream& file, const int size) const;

    void printArray(const System* systems, const int size) const;

    void testOperators(System* systems, const int size) const;

public:
    void run() const;
};

#endif