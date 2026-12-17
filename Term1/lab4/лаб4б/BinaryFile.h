#ifndef BINARYFILE_H
#define BINARYFILE_H

#include <istream>
#include <ostream>
using namespace std;

class BinaryFile
{
public:
    bool create(istream& input, const char* const fileName) const;

    bool print(ostream& output, const char* const fileName) const;

    bool change(const char* const fileName) const;
};

#endif