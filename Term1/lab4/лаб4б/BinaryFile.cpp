#include "BinaryFile.h"
#include <fstream>
using namespace std;

bool BinaryFile::create(istream& input,
    const char* const fileName) const
{
    ofstream file(fileName, ios::binary);

    if (!file)
        return false;

    int number;

    for (int i = 0; i < 10; i++)
    {
        if (!(input >> number))
            return false;

        file.write(reinterpret_cast<const char*>(&number),
            sizeof(number));

        if (!file)
            return false;
    }

    file.close();

    return static_cast<bool>(file);
}

bool BinaryFile::print(ostream& output,
    const char* const fileName) const
{
    ifstream file(fileName, ios::binary);

    if (!file)
        return false;

    int number;

    for (int i = 0; i < 10; i++)
    {
        if (!file.read(reinterpret_cast<char*>(&number),
            sizeof(number)))
            return false;

        output << number << " ";
    }

    output << endl;

    return true;
}

bool BinaryFile::change(const char* const fileName) const
{
    fstream file(fileName, ios::binary | ios::in | ios::out);

    if (!file)
        return false;

    int number;

    file.seekg(4 * sizeof(number), ios::beg);

    if (!file.read(reinterpret_cast<char*>(&number),
        sizeof(number)))
        return false;

    if (number % 2 == 0)
    {
        number = 77;

        file.seekp(0, ios::beg);

        for (int i = 0; i < 4; i++)
        {
            file.write(reinterpret_cast<const char*>(&number),
                sizeof(number));
        }
    }
    else
    {
        number = 88;

        file.seekp(5 * sizeof(number), ios::beg);

        for (int i = 0; i < 5; i++)
        {
            file.write(reinterpret_cast<const char*>(&number),
                sizeof(number));
        }
    }

    file.close();

    return static_cast<bool>(file);
}