#include "Bounds.h"

using namespace std;

double Bounds::smaller(double a, double b) const
{
    return a < b ? a : b;
}

double Bounds::smaller(double a, double b, double c) const
{
    return smaller(smaller(a, b), c);
}

double Bounds::smaller(double a, double b, double c, double d) const
{
    return smaller(smaller(a, b, c), d);
}

double Bounds::larger(double a, double b) const
{
    return a > b ? a : b;
}

double Bounds::larger(double a, double b, double c) const
{
    return larger(larger(a, b), c);
}
