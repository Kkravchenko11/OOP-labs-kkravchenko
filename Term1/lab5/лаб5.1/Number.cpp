#include "Number.h"
#include <iostream>
using namespace std;

template <typename T>
Number<T>::Number() : value(0) {}

template <typename T>
Number<T>::Number(const T& value) : value(value) {}

template <typename T>
void Number<T>::print() const { cout << value; }

template <typename T>
Number<T>& Number<T>::operator=(const Number<T>& other)
{
    value = other.value;
    return *this;
}

template <typename T>
Number<T> Number<T>::operator+(const Number<T>& other) const
{
    return Number<T>(value + other.value);
}

template class Number<int>;
template class Number<double>;
