#include "PhoneBook.h"
#include <utility>
using namespace std;

bool PhoneBook::addContact(const NAME& name,
    const NUMBER& number)
{
    return contacts.insert(make_pair(name, number)).second;
}

map<NAME, NUMBER>::const_iterator
PhoneBook::findContact(const NAME& name) const
{
    return contacts.find(name);
}

int PhoneBook::removeByLetter(const char* const letter)
{
    int count = 0;

    auto it = contacts.begin();

    while (it != contacts.end())
    {
        if (it->first.startsWith(letter))
        {
            it = contacts.erase(it);

            count++;
        }
        else
        {
            it++;
        }
    }

    return count;
}

const map<NAME, NUMBER>& PhoneBook::getContacts() const
{
    return contacts;
}