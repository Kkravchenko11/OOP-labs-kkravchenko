#ifndef APPLICATION_H
#define APPLICATION_H

#include "BinaryFile.h"
#include <fstream>
using namespace std;

class Application
{
private:
    void testFile(const char* const inputName,
        const char* const binaryName) const;

public:
    void run() const;
};

#endif