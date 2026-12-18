#ifndef NUMBER_H
#define NUMBER_H

class NUMBER
{
private:
    char* phone;

public:
    NUMBER(const char* const phone = "");

    NUMBER(const NUMBER& other);

    ~NUMBER();

    NUMBER& operator=(const NUMBER& other);

    void get() const;
};

#endif