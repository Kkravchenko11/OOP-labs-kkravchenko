#include "Date.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>
using namespace std;

Date::Date() : day(1), month(1), year(0)
{
}

bool Date::init(const int day,
    const int month,
    const int year)
{
    if (year < 0 || year > 9999 ||
        month < 1 || month > 12 || day < 1)
    {
        return false;
    }

    Date candidate;

    candidate.month = month;
    candidate.year = year;

    if (day > candidate.daysInMonth())
        return false;

    this->day = day;
    this->month = month;
    this->year = year;

    return true;
}

bool Date::isLeapYear() const
{
    return year % 400 == 0 ||
        (year % 4 == 0 && year % 100 != 0);
}

int Date::daysInMonth() const
{
    if (month == 2)
    {
        return isLeapYear() ? 29 : 28;
    }

    if (month == 4 || month == 6 ||
        month == 9 || month == 11)
    {
        return 30;
    }

    return 31;
}

long long Date::daysFromStart() const
{
    long long days = 0;

    Date current;

    for (int y = 0; y < year; y++)
    {
        current.year = y;

        days += current.isLeapYear() ? 366 : 365;
    }

    current.year = year;

    for (int m = 1; m < month; m++)
    {
        current.month = m;

        days += current.daysInMonth();
    }

    return days + day - 1;
}

long long operator-(const Date& a, const Date& b)
{
    long long difference =
        a.daysFromStart() - b.daysFromStart();

    return difference < 0 ? -difference : difference;
}

bool operator<(const Date& a, const Date& b)
{
    return a.daysFromStart() < b.daysFromStart();
}

Date& operator++(Date& date)
{
    if (date.day == 31 &&
        date.month == 12 &&
        date.year == 9999)
    {
        throw out_of_range("Досягнуто максимальної дати!");
    }

    date.day++;

    if (date.day > date.daysInMonth())
    {
        date.day = 1;

        date.month++;

        if (date.month > 12)
        {
            date.month = 1;

            date.year++;
        }
    }

    return date;
}

void Date::print() const
{
    cout << setfill('0')
        << setw(2) << day << "/"
        << setw(2) << month << "/"
        << setw(4) << year
        << setfill(' ');
}