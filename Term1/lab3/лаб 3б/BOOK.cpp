#define _CRT_SECURE_NO_WARNINGS

#include "BOOK.h"
#include <iostream>
#include <cstring>
using namespace std;

BOOK::BOOK() : pages(0)
{
    *title = '\0';
    *author = '\0';
}

BOOK::BOOK(const char* const title,
    const char* const author,
    const int pages)
    : pages(pages)
{
    strncpy(this->title, title, sizeof(this->title) - 1);
    *(this->title + sizeof(this->title) - 1) = '\0';

    strncpy(this->author, author, sizeof(this->author) - 1);
    *(this->author + sizeof(this->author) - 1) = '\0';
}

const char* BOOK::getTitle() const
{
    return title;
}

void BOOK::print() const
{
    cout << "Назва книги: " << title << endl;
    cout << "Автор: " << author << endl;
    cout << "Кількість сторінок: " << pages << endl;
}