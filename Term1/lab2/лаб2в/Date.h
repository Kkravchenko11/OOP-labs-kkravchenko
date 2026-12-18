#ifndef DATE_H
#define DATE_H

class Date
{
private:
    int day;
    int month;
    int year;

public:
    Date();

    bool init(const int day,
        const int month,
        const int year);

    bool isLeapYear() const;

    int daysInMonth() const;

    long long daysFromStart() const;

    friend long long operator-(const Date& a,
        const Date& b);

    friend bool operator<(const Date& a,
        const Date& b);

    friend Date& operator++(Date& date);

    void print() const;
};

#endif