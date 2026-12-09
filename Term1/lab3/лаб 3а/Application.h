#ifndef APPLICATION_H
#define APPLICATION_H

#include "SOBAKA.h"
#include "SPANIEL.h"
#include "DOG.h"
#include <fstream>
using namespace std;

class Application
{
private:
    bool readArray(ifstream& file, SOBAKA* dogs, SPANIEL* spaniels,
        DOG* bigDogs, const int size) const;

    void printArray(const SOBAKA* dogs, const SPANIEL* spaniels,
        const DOG* bigDogs, const int size) const;

public:
    void run() const;
};

#endif