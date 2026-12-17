#ifndef APPLICATION_H
#define APPLICATION_H

#include "RealNumberArray.h"
#include <fstream>
using namespace std;

class Application
{
private:
    bool readArray(istream& input,
        RealNumberArray& numbers) const;

    void printArray(const RealNumberArray& numbers) const;

    void testOperators(const RealNumberArray& numbers) const;

    void testArray() const;

public:
    void run() const;
};

#endif