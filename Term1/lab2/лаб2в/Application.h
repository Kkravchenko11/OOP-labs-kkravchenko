#ifndef APPLICATION_H
#define APPLICATION_H

#include "Date.h"
#include <fstream>
using namespace std;

class Application
{
private:
    bool readArray(istream& input,
        Date* dates,
        const int size) const;

    void testDates(const Date& first,
        const Date& second) const;

public:
    void run() const;
};

#endif