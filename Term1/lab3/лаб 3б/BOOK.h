#ifndef BOOK_H
#define BOOK_H

class BOOK
{
private:
    char title[128];
    char author[128];
    int pages;

public:
    BOOK();

    BOOK(const char* const title,
        const char* const author,
        const int pages);

    const char* getTitle() const;

    void print() const;
};

#endif