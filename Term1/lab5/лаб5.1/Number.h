#ifndef NUMBER_H
#define NUMBER_H

template <typename T>
class Number
{
private:
    T value;

public:
    Number();
    Number(const T& value);

    void print() const;

    Number<T>& operator=(const Number<T>& other);
    Number<T> operator+(const Number<T>& other) const;
};

#endif 