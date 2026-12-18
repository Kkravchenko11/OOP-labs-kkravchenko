#ifndef LIBRARY_H
#define LIBRARY_H

#include "BOOK.h"

class LIBRARY : public BOOK
{
private:
    bool available;
    int availableCount;
    int totalCount;

public:
    LIBRARY();

    LIBRARY(const char* const title,
        const char* const author,
        const int pages,
        const int availableCount,
        const int totalCount);

    bool isAvailable() const;

    bool takeBook();
    bool returnBook();

    void print() const;
};

#endif