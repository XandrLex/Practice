#pragma once
#include <exception>

using namespace std;

// Исключения
class bad_range : public exception 
{
public:
    const char* what() const noexcept override 
    {
        return "Index out of range";
    }
};

class bad_length : public exception 
{
public:
    const char* what() const noexcept override
    {
        return "Invalid array length";
    }
};

// Контейнер
class IntegerArray
{
private:
    int m_length{};
    int* m_data{};

public:
    IntegerArray();
    explicit IntegerArray(int length);
    ~IntegerArray();

    IntegerArray(const IntegerArray& a);
    IntegerArray& operator=(const IntegerArray& a);

    int& operator[](int index);

    void erase();
    void reallocate(int newLength);
    void resize(int newLength);

    void insertBefore(int value, int index);
    void remove(int index);

    void insertAtBeginning(int value);
    void insertAtEnd(int value);

    int getLength() const;
};

