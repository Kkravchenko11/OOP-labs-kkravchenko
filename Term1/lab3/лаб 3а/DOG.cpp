#include "DOG.h"
#include <iostream>
using namespace std;

DOG::DOG() : height(0)
{
    cout << "Конструктор DOG" << endl;
}

DOG::~DOG()
{
    cout << "Деструктор DOG" << endl;
}

void DOG::init(const double weight, const int age, const double height)
{
    SOBAKA::init(weight, age);

    this->height = height;
}

void DOG::print() const
{
    SOBAKA::print();

    cout << "Зріст: " << height << " см" << endl;
}

void DOG::golos() const
{
    SOBAKA::golos();
}