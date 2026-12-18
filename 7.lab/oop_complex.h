#pragma once
#include <cmath>
#include <iostream>

class Complex {
private:
    double re;
    double im;

public:
    Complex(double real = 0, double imag = 0);
    Complex(const Complex& other);

    Complex& operator=(const Complex& other);

    bool operator==(const Complex& other) const;
    bool operator!=(const Complex& other) const;

    Complex operator+() const;
    Complex operator-() const;

    Complex operator+(const Complex& other) const;
    Complex operator-(const Complex& other) const;
    Complex operator*(const Complex& other) const;
    Complex operator/(const Complex& other) const;

    Complex operator+(double scalar) const;
    Complex operator-(double scalar) const;
    Complex operator*(double scalar) const;
    Complex operator/(double scalar) const;

    friend Complex operator+(double scalar, const Complex& c);
    friend Complex operator-(double scalar, const Complex& c);
    friend Complex operator*(double scalar, const Complex& c);
    friend Complex operator/(double scalar, const Complex& c);

    Complex& operator+=(const Complex& other);
    Complex& operator-=(const Complex& other);
    Complex& operator*=(const Complex& other);
    Complex& operator/=(const Complex& other);

    Complex& operator+=(double scalar);
    Complex& operator-=(double scalar);
    Complex& operator*=(double scalar);
    Complex& operator/=(double scalar);

    double Real() const;
    void Real(double new_re);

    double Imag() const;
    void Imag(double new_im);

    double Abs() const;

    friend std::istream& operator>>(std::istream& is, Complex& c) {
        is >> c.re >> c.im;
        return is;
    }

    friend std::ostream& operator<<(std::ostream& os, const Complex& c) {
        os << c.re;
        if (c.im >= 0)
            os << "+" << c.im << "i";
        else
            os << c.im << "i";
        return os;
    }
};
