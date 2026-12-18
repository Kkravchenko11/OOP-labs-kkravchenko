#include "Application.h"
#include <iostream>
#include <cstdlib>
using namespace std;

bool Application::readData(ifstream& file,
    PhoneBook& phoneBook,
    char* buffer) const
{
    int size;

    if (!(file >> size) || size < 3 || size > 5)
        return false;

    char* name = buffer;
    char* surname = buffer + 64;
    char* phone = buffer + 128;

    char* searchName = buffer + 160;
    char* letter = buffer + 224;

    for (int i = 0; i < size; i++)
    {
        file >> ws;

        if (!file.getline(name, 64) ||
            !file.getline(surname, 64) ||
            !file.getline(phone, 32))
        {
            return false;
        }

        if (*name == '\0' ||
            *surname == '\0' ||
            *phone == '\0')
        {
            return false;
        }

        if (!phoneBook.addContact(NAME(name, surname),
            NUMBER(phone)))
        {
            return false;
        }
    }

    if (!file.getline(searchName, 64) ||
        !file.getline(letter, 8))
    {
        return false;
    }

    return *searchName != '\0' && *letter != '\0';
}

void Application::printAll(const PhoneBook& phoneBook) const
{
    const map<NAME, NUMBER>& contacts =
        phoneBook.getContacts();

    if (contacts.empty())
    {
        cout << "Телефонна книга порожня." << endl;
        return;
    }

    for (auto it = contacts.begin();
        it != contacts.end(); it++)
    {
        it->first.get();

        cout << " - ";

        it->second.get();

        cout << endl;
    }
}

void Application::searchContact(
    const PhoneBook& phoneBook,
    const char* const name) const
{
    auto it = phoneBook.findContact(NAME(name));

    if (it != phoneBook.getContacts().end())
    {
        cout << "Контакт знайдено: ";

        it->first.get();

        cout << " - ";

        it->second.get();

        cout << endl;
    }
    else
    {
        cout << "Контакт не знайдено!" << endl;
    }
}

void Application::printByLetter(
    const PhoneBook& phoneBook,
    const char* const letter) const
{
    const map<NAME, NUMBER>& contacts =
        phoneBook.getContacts();

    bool found = false;

    for (auto it = contacts.begin();
        it != contacts.end(); it++)
    {
        if (it->first.startsWith(letter))
        {
            it->first.get();

            cout << " - ";

            it->second.get();

            cout << endl;

            found = true;
        }
    }

    if (!found)
    {
        cout << "Контактів не знайдено!" << endl;
    }
}

void Application::run() const
{
    ifstream file("data.txt");

    if (!file.is_open())
    {
        cout << "Помилка відкриття файлу!" << endl;
        return;
    }

    PhoneBook phoneBook;

    char* buffer = static_cast<char*>(malloc(232));

    if (buffer == nullptr)
    {
        cout << "Помилка виділення пам'яті!" << endl;
        return;
    }

    try
    {
        if (!readData(file, phoneBook, buffer))
        {
            cout << "Помилка зчитування даних!" << endl;

            free(buffer);
            return;
        }

        file.close();

        const char* searchName = buffer + 160;
        const char* letter = buffer + 224;

        cout << "=== ТЕЛЕФОННА КНИГА ===" << endl;

        printAll(phoneBook);

        cout << "\n=== ПОШУК ЗА ІМЕНЕМ ===" << endl;

        cout << "Ім'я: " << searchName << endl;

        searchContact(phoneBook, searchName);

        cout << "\n=== ПОШУК ЗА ЛІТЕРОЮ ===" << endl;

        cout << "Прізвища на літеру " << letter << ":" << endl;

        printByLetter(phoneBook, letter);

        cout << "\n=== ВИДАЛЕННЯ КОНТАКТІВ ===" << endl;

        int deletedCount = phoneBook.removeByLetter(letter);

        cout << "Видалено контактів: "
            << deletedCount << endl;

        cout << "\n=== ОНОВЛЕНИЙ СПИСОК ===" << endl;

        printAll(phoneBook);
    }
    catch (...)
    {
        cout << "Помилка виконання програми!" << endl;
    }

    free(buffer);
}