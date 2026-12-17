#ifndef REALNUMBER_H
#define REALNUMBER_H

#include <iostream>
using namespace std;

class RealNumber
{
private:
    double value;
    static int count;

public:
    RealNumber(const double value = 0);
    RealNumber(const RealNumber& other);
    ~RealNumber();

    static int getCount();

    bool operator==(const RealNumber& other) const;

    friend bool operator!=(const RealNumber& a,
        const RealNumber& b);

    bool operator<(const RealNumber& other) const;

    friend bool operator>(const RealNumber& a,
        const RealNumber& b);

    bool operator<=(const RealNumber& other) const;

    friend bool operator>=(const RealNumber& a,
        const RealNumber& b);

    RealNumber operator+(const RealNumber& other) const;
    RealNumber operator-(const RealNumber& other) const;
    RealNumber operator*(const RealNumber& other) const;
    RealNumber operator/(const RealNumber& other) const;

    RealNumber& operator=(const RealNumber& other);

    friend RealNumber& operator++(RealNumber& number);
    friend RealNumber operator++(RealNumber& number, int);

    friend RealNumber& operator--(RealNumber& number);
    friend RealNumber operator--(RealNumber& number, int);

    friend istream& operator>>(istream& input,
        RealNumber& number);

    friend ostream& operator<<(ostream& output,
        const RealNumber& number);
};

#endif