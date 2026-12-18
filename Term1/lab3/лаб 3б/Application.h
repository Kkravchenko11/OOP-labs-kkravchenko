#ifndef APPLICATION_H
#define APPLICATION_H

#include "LIBRARY.h"
#include <fstream>
using namespace std;

class Application
{
private:
    bool readArray(ifstream& file,
        LIBRARY* books,
        const int size) const;

    void printArray(const LIBRARY* books,
        const int size) const;

    LIBRARY* findBook(LIBRARY* books,
        const int size,
        const char* const title) const;

    void testBooks(LIBRARY* books,
        const int size,
        const char* const searchTitle,
        const char* const missingTitle) const;

public:
    void run() const;
};

#endif