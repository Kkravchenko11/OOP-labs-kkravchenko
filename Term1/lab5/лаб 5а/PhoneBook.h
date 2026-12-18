#ifndef PHONEBOOK_H
#define PHONEBOOK_H

#include "NAME.h"
#include "NUMBER.h"
#include <map>
using namespace std;

class PhoneBook
{
private:
    map<NAME, NUMBER> contacts;

public:
    bool addContact(const NAME& name,
        const NUMBER& number);

    map<NAME, NUMBER>::const_iterator findContact(
        const NAME& name) const;

    int removeByLetter(const char* const letter);

    const map<NAME, NUMBER>& getContacts() const;
};

#endif