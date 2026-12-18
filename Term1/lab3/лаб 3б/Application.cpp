#include "Application.h"
#include <iostream>
#include <cstring>
using namespace std;

bool Application::readArray(ifstream& file,
    LIBRARY* books,
    const int size) const
{
    char title[128];
    char author[128];

    int pages;
    int availableCount;
    int totalCount;

    for (int i = 0; i < size; i++)
    {
        file >> ws;

        if (!file.getline(title, sizeof(title)) ||
            !file.getline(author, sizeof(author)))
        {
            return false;
        }

        if (!(file >> pages >> availableCount >> totalCount))
        {
            return false;
        }

        if (pages <= 0 || totalCount <= 0 ||
            availableCount < 0 ||
            availableCount > totalCount)
        {
            return false;
        }

        *(books + i) = LIBRARY(title, author, pages,
            availableCount, totalCount);
    }

    return true;
}


void Application::printArray(const LIBRARY* books,
    const int size) const
{
    for (int i = 0; i < size; i++)
    {
        cout << "\nКнига " << i + 1 << ":" << endl;

        (books + i)->print();
    }
}

LIBRARY* Application::findBook(LIBRARY* books,
    const int size,
    const char* const title) const
{
    for (int i = 0; i < size; i++)
    {
        if (strcmp((books + i)->getTitle(), title) == 0)
        {
            return books + i;
        }
    }

    return nullptr;
}

void Application::testBooks(
    LIBRARY* books,
    const int size,
    const char* const searchTitle,
    const char* const missingTitle) const
{
    cout << "\n=== ПОШУК КНИГИ ===" << endl;

    cout << "Шукаємо: " << searchTitle << endl;

    LIBRARY* foundBook =
        findBook(books, size, searchTitle);

    if (foundBook != nullptr)
    {
        cout << "Книгу знайдено!" << endl;

        if (foundBook->isAvailable())
            cout << "Книга є в бібліотеці." << endl;
        else
            cout << "Усі екземпляри на руках." << endl;
    }
    else
    {
        cout << "Книгу не знайдено!" << endl;
    }

    cout << "\nШукаємо: " << missingTitle << endl;

    if (findBook(books, size, missingTitle) == nullptr)
        cout << "Такої книги в бібліотеці немає." << endl;
    else
        cout << "Книгу знайдено!" << endl;

    cout << "\n=== ВИДАЧА КНИГИ ===" << endl;

    cout << "Книга: " << books->getTitle() << endl;

    if (books->takeBook())
        cout << "Читач отримав книгу." << endl;
    else
        cout << "Книга недоступна." << endl;

    books->print();

    cout << "\n=== НЕДОСТУПНА КНИГА ===" << endl;

    cout << "Книга: "
        << (books + 1)->getTitle() << endl;

    if ((books + 1)->takeBook())
        cout << "Читач отримав книгу." << endl;
    else
        cout << "Усі екземпляри книги на руках." << endl;

    cout << "\n=== ПОВЕРНЕННЯ СТОРОННЬОЇ КНИГИ ==="
        << endl;

    cout << "Книга: "
        << (books + 2)->getTitle() << endl;

    if ((books + 2)->returnBook())
    {
        cout << "Книгу повернено." << endl;
    }
    else
    {
        cout << "Повернення неможливе!" << endl;

        cout << "Усі зареєстровані екземпляри вже в бібліотеці."
            << endl;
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

    int size;

    if (!(file >> size) || size != 3)
    {
        cout << "Необхідно ввести три книги!" << endl;
        return;
    }

    LIBRARY* books = new LIBRARY[size];

    char searchTitle[128];
    char missingTitle[128];

    if (!readArray(file, books, size) ||
        !(file >> ws).getline(searchTitle, sizeof(searchTitle)) ||
        !file.getline(missingTitle, sizeof(missingTitle)))
    {
        cout << "Помилка зчитування даних!" << endl;

        delete[] books;
        return;
    }

    file.close();

    cout << "=== СПИСОК КНИГ ===" << endl;

    printArray(books, size);

    testBooks(books, size, searchTitle, missingTitle);

    cout << "\n=== ОНОВЛЕНИЙ СПИСОК КНИГ ===" << endl;

    printArray(books, size);

    delete[] books;
}