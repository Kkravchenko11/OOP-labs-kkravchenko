#include "RealNumber.h"
#include <stdexcept>
using namespace std;

int RealNumber::count = 0;

RealNumber::RealNumber(const double value) : value(value)
{
    count++;
}

RealNumber::RealNumber(const RealNumber& other)
    : value(other.value)
{
    count++;
}

RealNumber::~RealNumber()
{
    count--;
}

int RealNumber::getCount()
{
    return count;
}


bool RealNumber::operator==(const RealNumber& other) const
{
    return value == other.value;
}

bool operator!=(const RealNumber& a, const RealNumber& b)
{
    return !(a == b);
}

bool RealNumber::operator<(const RealNumber& other) const
{
    return value < other.value;
}

bool operator>(const RealNumber& a, const RealNumber& b)
{
    return b < a;
}

bool RealNumber::operator<=(const RealNumber& other) const
{
    return *this < other || *this == other;
}

bool operator>=(const RealNumber& a, const RealNumber& b)
{
    return b <= a;
}


RealNumber RealNumber::operator+(const RealNumber& other) const
{
    return RealNumber(value + other.value);
}

RealNumber RealNumber::operator-(const RealNumber& other) const
{
    return RealNumber(value - other.value);
}

RealNumber RealNumber::operator*(const RealNumber& other) const
{
    return RealNumber(value * other.value);
}

RealNumber RealNumber::operator/(const RealNumber& other) const
{
    if (other.value == 0)
        throw domain_error("Ділення на нуль!");

    return RealNumber(value / other.value);
}


RealNumber& RealNumber::operator=(const RealNumber& other)
{
    value = other.value;

    return *this;
}


RealNumber& operator++(RealNumber& number)
{
    ++number.value;

    return number;
}


RealNumber operator++(RealNumber& number, int)
{
    RealNumber old(number);

    ++number;

    return old;
}

RealNumber& operator--(RealNumber& number)
{
    --number.value;

    return number;
}


RealNumber operator--(RealNumber& number, int)
{
    RealNumber old(number);

    --number;

    return old;
}


istream& operator>>(istream& input, RealNumber& number)
{
    return input >> number.value;
}


ostream& operator<<(ostream& output, const RealNumber& number)
{
    return output << number.value;
}