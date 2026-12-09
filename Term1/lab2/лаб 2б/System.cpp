#include "System.h"
#include <iostream>
using namespace std;

System::System(const bool c1, const bool c2, const bool c3)
    : condition1(c1), condition2(c2), condition3(c3)
{
}

bool System::operator&&(const System& other) const
{
    return condition1 && condition2 && other.condition3;
}

bool operator||(const System& left, const System& right)
{
    return left.condition1 || left.condition2 || left.condition3 ||
        right.condition1 || right.condition2 || right.condition3;
}

bool System::operator!()
{
    condition3 = !condition3;
    return condition3;
}

void System::print() const
{
    cout << "Умова 1: " << condition1 << endl;
    cout << "Умова 2: " << condition2 << endl;
    cout << "Умова 3: " << condition3 << endl;
}