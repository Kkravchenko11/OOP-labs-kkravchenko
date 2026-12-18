#define _CRT_SECURE_NO_WARNINGS

#include "NAME.h"
#include <iostream>
#include <cstring>
#include <cstdlib>
#include <new>
using namespace std;

NAME::NAME(const char* const name,
    const char* const surname)
{
    this->name = static_cast<char*>(malloc(128));

    if (this->name == nullptr)
        throw bad_alloc();

    this->surname = this->name + 64;

    copyData(name, surname);
}

NAME::NAME(const NAME& other)
    : NAME(other.name, other.surname)
{
}

NAME::~NAME()
{
    free(name);
}

void NAME::copyData(const char* const name,
    const char* const surname)
{
    strncpy(this->name, name, 63);
    *(this->name + 63) = '\0';

    strncpy(this->surname, surname, 63);
    *(this->surname + 63) = '\0';
}

NAME& NAME::operator=(const NAME& other)
{
    if (this != &other)
    {
        copyData(other.name, other.surname);
    }

    return *this;
}

bool NAME::operator<(const NAME& other) const
{
    return strcmp(name, other.name) < 0;
}

bool NAME::startsWith(const char* const letter) const
{
    return *letter != '\0' &&
        strncmp(surname, letter, strlen(letter)) == 0;
}

void NAME::get() const
{
    cout << name << " " << surname;
}