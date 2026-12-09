#ifndef DOG_H
#define DOG_H

#include "SOBAKA.h"

class DOG : public SOBAKA
{
private:
    double height;

public:
    DOG();
    ~DOG();

    void init(const double weight, const int age, const double height);

    void print() const;
    void golos() const;
};

#endif