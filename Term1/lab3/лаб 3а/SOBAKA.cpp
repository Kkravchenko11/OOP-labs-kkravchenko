#include "SOBAKA.h"
#include <iostream>
using namespace std;

SOBAKA::SOBAKA() : weight(0), age(0)
{
    cout << "Конструктор SOBAKA" << endl;
}

SOBAKA::~SOBAKA()
{
    cout << "Деструктор SOBAKA" << endl;
}

void SOBAKA::init(const double weight, const int age)
{
    this->weight = weight;
    this->age = age;
}

void SOBAKA::print() const
{
    cout << "Вага: " << weight << " кг" << endl;
    cout << "Вік: " << age << " р." << endl;
}

void SOBAKA::golos() const
{
    if (weight >= 10)
        cout << "ГАВ" << endl;
    else
        cout << "гав" << endl;
}