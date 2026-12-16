#include "Bounds.h"

double Bounds::min(double a, double b) const
{
    return a < b ? a : b;
}

double Bounds::min(double a, double b, double c) const
{
    return min(min(a, b), c);
}

double Bounds::min(double a, double b, double c, double d) const
{
    return min(min(a, b, c), d);
}

double Bounds::max(double a, double b) const
{
    return a > b ? a : b;
}

double Bounds::max(double a, double b, double c) const
{
    return max(max(a, b), c);
}
