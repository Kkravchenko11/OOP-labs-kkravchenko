#ifndef APPLICATION_H
#define APPLICATION_H

#include "Number.h"
#include <fstream>
using namespace std;

class Application
{
private:
    template <typename T>
    Number<T>* readArray(ifstream& file,
        const int size) const;

    template <typename T>
    void printArray(const Number<T>* numbers,
        const int size) const;

    template <typename T>
    void testOperators(const Number<T>* numbers) const;

public:
    void run() const;
};

#endif