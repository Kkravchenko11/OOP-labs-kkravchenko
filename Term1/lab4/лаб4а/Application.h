#ifndef APPLICATION_H
#define APPLICATION_H

#include "NumberArray.h"
#include <fstream>
using namespace std;

class Application
{
private:
    bool showFile(const char* const fileName) const;

    void process(istream& input, const bool interactive) const;

public:
    void run() const;
};

#endif