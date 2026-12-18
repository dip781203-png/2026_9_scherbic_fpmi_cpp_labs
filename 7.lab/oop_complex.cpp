#include "oop_complex.h"

Complex::Complex(double real, double imag) : re(real), im(imag) {}

Complex::Complex(const Complex& other) : re(other.re), im(other.im) {}

Complex& Complex::operator=(const Complex& other) {
    if (this != &other) {
        re = other.re;
        im = other.im;
    }
    return *this;
}

bool Complex::operator==(const Complex& other) const {
    return re == other.re && im == other.im;
}

bool Complex::operator!=(const Complex& other) const {
    return !(*this == other);
}

Complex Complex::operator+() const {
    return Complex(re, im);
}

Complex Complex::operator-() const {
    return Complex(-re, -im);
}

Complex Complex::operator+(const Complex& other) const {
    return Complex(re + other.re, im + other.im);
}

Complex Complex::operator-(const Complex& other) const {
    return Complex(re - other.re, im - other.im);
}

Complex Complex::operator*(const Complex& other) const {
    return Complex(
        re * other.re - im * other.im,
        re * other.im + im * other.re
    );
}

Complex Complex::operator/(const Complex& other) const {
    double denom = other.re * other.re + other.im * other.im;
    return Complex(
        (re * other.re + im * other.im) / denom,
        (im * other.re - re * other.im) / denom
    );
}

Complex Complex::operator+(double scalar) const {
    return Complex(re + scalar, im);
}

Complex Complex::operator-(double scalar) const {
    return Complex(re - scalar, im);
}

Complex Complex::operator*(double scalar) const {
    return Complex(re * scalar, im * scalar);
}

Complex Complex::operator/(double scalar) const {
    return Complex(re / scalar, im / scalar);
}

Complex operator+(double scalar, const Complex& c) {
    return Complex(scalar + c.re, c.im);
}

Complex operator-(double scalar, const Complex& c) {
    return Complex(scalar - c.re, -c.im);
}

Complex operator*(double scalar, const Complex& c) {
    return Complex(scalar * c.re, scalar * c.im);
}

Complex operator/(double scalar, const Complex& c) {
    double denom = c.re * c.re + c.im * c.im;
    return Complex(
        (scalar * c.re) / denom,
        (-scalar * c.im) / denom
    );
}

Complex& Complex::operator+=(const Complex& other) {
    re += other.re;
    im += other.im;
    return *this;
}

Complex& Complex::operator-=(const Complex& other) {
    re -= other.re;
    im -= other.im;
    return *this;
}

Complex& Complex::operator*=(const Complex& other) {
    double new_re = re * other.re - im * other.im;
    double new_im = re * other.im + im * other.re;
    re = new_re;
    im = new_im;
    return *this;
}

Complex& Complex::operator/=(const Complex& other) {
    double denom = other.re * other.re + other.im * other.im;
    double new_re = (re * other.re + im * other.im) / denom;
    double new_im = (im * other.re - re * other.im) / denom;
    re = new_re;
    im = new_im;
    return *this;
}

Complex& Complex::operator+=(double scalar) {
    re += scalar;
    return *this;
}

Complex& Complex::operator-=(double scalar) {
    re -= scalar;
    return *this;
}

Complex& Complex::operator*=(double scalar) {
    re *= scalar;
    im *= scalar;
    return *this;
}

Complex& Complex::operator/=(double scalar) {
    re /= scalar;
    im /= scalar;
    return *this;
}
double Complex::Real() const {
    return re;
}

void Complex::Real(double new_re) {
    re = new_re;
}

double Complex::Imag() const {
    return im;
}

void Complex::Imag(double new_im) {
    im = new_im;
}

double Complex::Abs() const {
    return std::sqrt(re * re + im * im);
}
