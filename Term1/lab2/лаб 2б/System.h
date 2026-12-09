#ifndef SYSTEM_H
#define SYSTEM_H

class System
{
private:
    bool condition1;
    bool condition2;
    bool condition3;

public:
    System(const bool c1 = false, const bool c2 = false,
        const bool c3 = false);

    bool operator&&(const System& other) const;

    friend bool operator||(const System& left, const System& right);

    bool operator!();

    void print() const;
};

#endif