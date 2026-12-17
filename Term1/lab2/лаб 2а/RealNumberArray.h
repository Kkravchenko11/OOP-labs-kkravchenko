#ifndef REALNUMBERARRAY_H
#define REALNUMBERARRAY_H

#include "RealNumber.h"

class RealNumberArray
{
private:
    RealNumber* numbers;
    int size;

    RealNumberArray(const RealNumberArray&) = delete;
    RealNumberArray& operator=(const RealNumberArray&) = delete;

public:
    RealNumberArray(const int size);
    ~RealNumberArray();

    int getSize() const;

    RealNumber& operator[](const int index);

    const RealNumber& operator[](const int index) const;

    RealNumber findMax() const;
    RealNumber findMin() const;
    RealNumber average() const;
};

#endif