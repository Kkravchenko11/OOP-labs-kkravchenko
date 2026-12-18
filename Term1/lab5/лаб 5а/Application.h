#ifndef APPLICATION_H
#define APPLICATION_H

#include "PhoneBook.h"
#include <fstream>
using namespace std;

class Application
{
private:
    bool readData(ifstream& file,
        PhoneBook& phoneBook,
        char* buffer) const;

    void printAll(const PhoneBook& phoneBook) const;

    void searchContact(const PhoneBook& phoneBook,
        const char* const name) const;

    void printByLetter(const PhoneBook& phoneBook,
        const char* const letter) const;

public:
    void run() const;
};

#endif