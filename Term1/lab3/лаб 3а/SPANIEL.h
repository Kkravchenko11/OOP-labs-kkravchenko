#ifndef SPANIEL_H
#define SPANIEL_H

#include "SOBAKA.h"
#include <string>
using namespace std;

class SPANIEL : public SOBAKA
{
private:
    string color;

public:
    SPANIEL();
    ~SPANIEL();

    void init(const double weight, const int age, const string& color);

    void print() const;
    void golos() const;
};

#endif