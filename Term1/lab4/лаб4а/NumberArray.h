#ifndef NUMBERARRAY_H
#define NUMBERARRAY_H

#include <istream>
#include <ostream>
using namespace std;

class NumberArray
{
private:
    int* numbers;
    int size;

    NumberArray(const NumberArray&) = delete;
    NumberArray& operator=(const NumberArray&) = delete;

public:
    NumberArray(const int size);
    ~NumberArray();

    bool read(istream& input);
    void write(ostream& output) const;
    long long sum() const;
};

#endif