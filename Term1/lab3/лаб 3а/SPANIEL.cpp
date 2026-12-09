#include "SPANIEL.h"
#include <iostream>
using namespace std;

SPANIEL::SPANIEL()
{
    cout << "Конструктор SPANIEL" << endl;
}

SPANIEL::~SPANIEL()
{
    cout << "Деструктор SPANIEL" << endl;
}

void SPANIEL::init(const double weight, const int age, const string& color)
{
    SOBAKA::init(weight, age);

    this->color = color;
}

void SPANIEL::print() const
{
    SOBAKA::print();

    cout << "Колір: " << color << endl;
}

void SPANIEL::golos() const
{
    SOBAKA::golos();
}