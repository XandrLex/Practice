#include "IntegerArray.h"
#include <algorithm>

using namespace std;

// Конструкторы
IntegerArray::IntegerArray() = default;

IntegerArray::IntegerArray(int length) : m_length(length)
{
    if (length < 0)
        throw bad_length();

    if (length > 0)
        m_data = new int[static_cast<size_t>(length)] {};
}

// Деструктор
IntegerArray::~IntegerArray()
{
    delete[] m_data;
}

// Копирование
IntegerArray::IntegerArray(const IntegerArray& a) : IntegerArray(a.getLength())
{
    copy_n(a.m_data, m_length, m_data);
}

IntegerArray& IntegerArray::operator=(const IntegerArray& a)
{
    if (this == &a)
        return *this;

    reallocate(a.getLength());
    copy_n(a.m_data, m_length, m_data);

    return *this;
}

// Очистка
void IntegerArray::erase()
{
    delete[] m_data;
    m_data = nullptr;
    m_length = 0;
}

// Доступ
int& IntegerArray::operator[](int index)
{
    if (index < 0 || index >= m_length)
        throw bad_range();

    return m_data[index];
}

// Управление размером
void IntegerArray::reallocate(int newLength)
{
    if (newLength < 0)
        throw bad_length();

    erase();

    if (newLength == 0)
        return;

    m_data = new int[static_cast<size_t>(newLength)];
    m_length = newLength;
}

void IntegerArray::resize(int newLength)
{
    if (newLength < 0)
        throw bad_length();

    if (newLength == m_length)
        return;

    if (newLength == 0)
    {
        erase();
        return;
    }

    int* data{ new int[static_cast<size_t>(newLength)] };

    int elementsToCopy{ (newLength > m_length) ? m_length : newLength };
    copy_n(m_data, elementsToCopy, data);

    delete[] m_data;
    m_data = data;
    m_length = newLength;
}

// Вставка
void IntegerArray::insertBefore(int value, int index)
{
    if (index < 0 || index > m_length)
        throw bad_range();

    int* data{ new int[static_cast<size_t>(m_length + 1)] };

    copy_n(m_data, index, data);
    data[index] = value;
    copy_n(m_data + index, m_length - index, data + index + 1);

    delete[] m_data;
    m_data = data;
    ++m_length;
}

// Удаление
void IntegerArray::remove(int index)
{
    if (index < 0 || index >= m_length)
        throw bad_range();

    if (m_length == 1)
    {
        erase();
        return;
    }

    int* data{ new int[static_cast<size_t>(m_length - 1)] };

    copy_n(m_data, index, data);
    copy_n(m_data + index + 1, m_length - index - 1, data + index);

    delete[] m_data;
    m_data = data;
    --m_length;
}

// Добавляет элемент в начало контейнера
void IntegerArray::insertAtBeginning(int value)
{
    insertBefore(value, 0);
}
// Добавляет элемент в конец контейнера
void IntegerArray::insertAtEnd(int value)
{
    insertBefore(value, m_length);
}
// Возвращает текущее количество элементов в массиве
int IntegerArray::getLength() const
{
    return m_length;
}
