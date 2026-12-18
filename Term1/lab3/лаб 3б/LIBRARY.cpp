#include "LIBRARY.h"
#include <iostream>
using namespace std;

LIBRARY::LIBRARY()
    : available(false), availableCount(0), totalCount(0)
{
}

LIBRARY::LIBRARY(const char* const title,
    const char* const author,
    const int pages,
    const int availableCount,
    const int totalCount)
    : BOOK(title, author, pages),
    available(availableCount > 0),
    availableCount(availableCount),
    totalCount(totalCount)
{
}

bool LIBRARY::isAvailable() const
{
    return available;
}

bool LIBRARY::takeBook()
{
    if (!available)
        return false;

    availableCount--;

    available = availableCount > 0;

    return true;
}

bool LIBRARY::returnBook()
{
    if (availableCount >= totalCount)
        return false;

    availableCount++;

    available = true;

    return true;
}

void LIBRARY::print() const
{
    BOOK::print();

    cout << "Наявність: ";

    if (available)
        cout << "Є в бібліотеці" << endl;
    else
        cout << "Усі екземпляри на руках" << endl;

    cout << "Екземплярів у наявності: "
        << availableCount << endl;

    cout << "Зареєстровано екземплярів: "
        << totalCount << endl;
}