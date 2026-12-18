#ifndef NAME_H
#define NAME_H

class NAME
{
private:
    char* name;
    char* surname;

    void copyData(const char* const name,
        const char* const surname);

public:
    NAME(const char* const name = "",
        const char* const surname = "");

    NAME(const NAME& other);

    ~NAME();

    NAME& operator=(const NAME& other);

    bool operator<(const NAME& other) const;

    bool startsWith(const char* const letter) const;

    void get() const;
};

#endif