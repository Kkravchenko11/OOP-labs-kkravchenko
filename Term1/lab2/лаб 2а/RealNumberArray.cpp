#include "RealNumberArray.h"
#include <stdexcept>
using namespace std;

RealNumberArray::RealNumberArray(const int size)
    : numbers(nullptr), size(size)
{
    if (size <= 0)
        throw invalid_argument("Некоректний розмір!");

    numbers = new RealNumber[size];
}

RealNumberArray::~RealNumberArray()
{
    delete[] numbers;
}

int RealNumberArray::getSize() const
{
    return size;
}


RealNumber& RealNumberArray::operator[](const int index)
{
    if (index < 0 || index >= size)
        throw out_of_range("Некоректний індекс!");

    return *(numbers + index);
}

const RealNumber& RealNumberArray::operator[](const int index) const
{
    if (index < 0 || index >= size)
        throw out_of_range("Некоректний індекс!");

    return *(numbers + index);
}


RealNumber RealNumberArray::findMax() const
{
    RealNumber result = *numbers;

    for (int i = 1; i < size; i++)
    {
        if (*(numbers + i) > result)
        {
            result = *(numbers + i);
        }
    }

    return result;
}


RealNumber RealNumberArray::findMin() const
{
    RealNumber result = *numbers;

    for (int i = 1; i < size; i++)
    {
        if (*(numbers + i) < result)
        {
            result = *(numbers + i);
        }
    }

    return result;
}

RealNumber RealNumberArray::average() const
{
    RealNumber sum;

    for (int i = 0; i < size; i++)
    {
        sum = sum + *(numbers + i);
    }

    return sum / RealNumber(size);
}