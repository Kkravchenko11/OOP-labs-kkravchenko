#include "NumberArray.h"
using namespace std;

NumberArray::NumberArray(const int size)
    : numbers(new int[size]), size(size)
{
}

NumberArray::~NumberArray()
{
    delete[] numbers;
}

bool NumberArray::read(istream& input)
{
    for (int i = 0; i < size; i++)
    {
        if (!(input >> *(numbers + i)))
            return false;
    }

    return true;
}

void NumberArray::write(ostream& output) const
{
    for (int i = 0; i < size; i++)
    {
        output << *(numbers + i) << " ";
    }

    output << endl;
}

long long NumberArray::sum() const
{
    long long result = 0;

    for (int i = 0; i < size; i++)
    {
        result += *(numbers + i);
    }

    return result;
}