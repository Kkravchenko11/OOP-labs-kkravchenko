#define _CRT_SECURE_NO_WARNINGS

#include "NUMBER.h"
#include <iostream>
#include <cstring>
#include <cstdlib>
#include <new>
using namespace std;

NUMBER::NUMBER(const char* const phone)
{
    this->phone = static_cast<char*>(malloc(32));

    if (this->phone == nullptr)
        throw bad_alloc();

    strncpy(this->phone, phone, 31);

    *(this->phone + 31) = '\0';
}

NUMBER::NUMBER(const NUMBER& other)
    : NUMBER(other.phone)
{
}

NUMBER::~NUMBER()
{
    free(phone);
}

NUMBER& NUMBER::operator=(const NUMBER& other)
{
    if (this != &other)
    {
        strncpy(phone, other.phone, 31);

        *(phone + 31) = '\0';
    }

    return *this;
}

void NUMBER::get() const
{
    cout << phone;
}