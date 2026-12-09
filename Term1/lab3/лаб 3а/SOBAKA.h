#ifndef SOBAKA_H
#define SOBAKA_H

class SOBAKA
{
private:
    double weight;
    int age;

public:
    SOBAKA();
    ~SOBAKA();

    void init(const double weight, const int age);

    void print() const;
    void golos() const;
};

#endif