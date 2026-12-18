#include "vector_impl.h"

void Vector::deallocate() {
    delete[] data;
    data = nullptr;
    sz = 0;
    cap = 0;
}

Vector::Vector() : data(nullptr), sz(0), cap(0) {}

Vector::Vector(size_t size) : sz(size), cap(size) {
    if (size == 0) {
        data = nullptr;
    } else {
        data = new int[size]();
    }
}

Vector::Vector(std::initializer_list<int> init)
    : sz(init.size()), cap(init.size()) {
    if (cap == 0) {
        data = nullptr;
    } else {
        data = new int[cap];
        size_t i = 0;
        for (int val : init) {
            data[i++] = val;
        }
    }
}

Vector::Vector(const Vector& other) : sz(other.sz), cap(other.cap) {
    if (cap == 0) {
        data = nullptr;
    } else {
        data = new int[cap];
        for (size_t i = 0; i < sz; ++i) {
            data[i] = other.data[i];
        }
    }
}

Vector& Vector::operator=(const Vector& other) {
    if (this != &other) {
        delete[] data;
        sz = other.sz;
        cap = other.cap;
        if (cap == 0) {
            data = nullptr;
        } else {
            data = new int[cap];
            for (size_t i = 0; i < sz; ++i) {
                data[i] = other.data[i];
            }
        }
    }
    return *this;
}

Vector::~Vector() {
    delete[] data;
}

void Vector::Swap(Vector& other) {
    int* tmpData = data;
    size_t tmpSz = sz;
    size_t tmpCap = cap;

    data = other.data;
    sz = other.sz;
    cap = other.cap;

    other.data = tmpData;
    other.sz = tmpSz;
    other.cap = tmpCap;
}

int& Vector::operator[](size_t index) {
    return data[index];
}

const int& Vector::operator[](size_t index) const {
    return data[index];
}

int& Vector::At(size_t index) {
    if (index >= sz) {
        throw std::out_of_range("Index out of range");
    }
    return data[index];
}

const int& Vector::At(size_t index) const {
    if (index >= sz) {
        throw std::out_of_range("Index out of range");
    }
    return data[index];
}

size_t Vector::Size() const {
    return sz;
}

size_t Vector::Capacity() const {
    return cap;
}

void Vector::PushBack(int value) {
    if (sz == cap) {
        size_t new_cap = (cap == 0) ? 1 : cap * 2;
        int* new_data = new int[new_cap];
        for (size_t i = 0; i < sz; ++i) {
            new_data[i] = data[i];
        }
        delete[] data;
        data = new_data;
        cap = new_cap;
    }
    data[sz++] = value;
}

void Vector::PopBack() {
    if (sz > 0) {
        --sz;
    }
}

void Vector::Clear() {
    sz = 0;
}

void Vector::Reserve(size_t new_capacity) {
    if (new_capacity <= cap) {
        return;
    }
    int* new_data = new int[new_capacity];
    for (size_t i = 0; i < sz; ++i) {
        new_data[i] = data[i];
    }
    delete[] data;
    data = new_data;
    cap = new_capacity;
}
