#pragma once
#include <initializer_list>
#include <stdexcept>
#include <iostream>

class Vector {
private:
    int* data;
    size_t sz;
    size_t cap;

    void deallocate();

public:
    Vector();
    explicit Vector(size_t size);
    Vector(std::initializer_list<int> init);
    Vector(const Vector& other);
    Vector& operator=(const Vector& other);
    ~Vector();

    void Swap(Vector& other);

    int& operator[](size_t index);
    const int& operator[](size_t index) const;

    int& At(size_t index);
    const int& At(size_t index) const;

    size_t Size() const;
    size_t Capacity() const;

    void PushBack(int value);
    void PopBack();
    void Clear();
    void Reserve(size_t new_capacity);

    friend std::ostream& operator<<(std::ostream& os, const Vector& v) {
        os << "[";
        for (size_t i = 0; i < v.sz; ++i) {
            if (i > 0) os << ", ";
            os << v.data[i];
        }
        os << "]";
        return os;
    }
};
