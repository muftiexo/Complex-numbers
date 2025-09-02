#include "ComplexNumbers.h"
#include <cmath>
#include <stdexcept>

ComplexNumber::ComplexNumber() : real(0.0), imaginary(0.0) {}
ComplexNumber::ComplexNumber(double r, double i) : real(r), imaginary(i) {} //default
ComplexNumber::ComplexNumber(const ComplexNumber& other) : real(other.real), imaginary(other.imaginary) {}//copy
ComplexNumber::~ComplexNumber() {}

//Stream Operators
ostream& operator<<(ostream& os, const ComplexNumber& c) {
	//Output are either a + bi or a - bi
	if (c.imaginary >= 0) {
		os << c.real << " + " << c.imaginary << "i";
	}
	else {
		os << c.real << " - " << -c.imaginary << "i";
	}
	return os;
}

istream& operator>>(istream& is, ComplexNumber& c) {
	is >> c.real >> c.imaginary;
	return is;
}

//Arithmetic Operators
ComplexNumber ComplexNumber::operator+(const ComplexNumber& other) const {
	return ComplexNumber(real + other.real, imaginary + other.imaginary);
}

ComplexNumber ComplexNumber::operator-(const ComplexNumber& other) const {
	return ComplexNumber(real - other.real, imaginary - other.imaginary);
}

ComplexNumber ComplexNumber::operator*(const ComplexNumber& other) const {
	// (a+bi)(c+di) = (ac-bd) + i(ad+bc)
	double r = ((real * other.real) - (imaginary * other.imaginary));
	double i = ((real * other.imaginary) + (imaginary * other.real));
	return ComplexNumber(r, i);
}

ComplexNumber ComplexNumber::operator/(const ComplexNumber& other) const {
	//(a+bi)/(c+di) = [((ac + bd) + i(bc - ad))/(c^2+d^2)]

	//Make sure (c^2+d^2) isn't equal to 0
	double denominator = ((other.real * other.real) + (other.imaginary * other.imaginary));
	if (denominator == 0.0) {
		throw overflow_error("Division by zero in ComplexNumber::operator/()");
	}

	double r = ((real * other.real) + (imaginary * other.imaginary)) / denominator;
	double i = ((imaginary * other.real) - (real * other.imaginary)) / denominator;
	return ComplexNumber(r, i);
}

//Arithmetic Prefix
ComplexNumber& ComplexNumber::operator++() {
	++real;
	++imaginary;
	return *this;
}

ComplexNumber& ComplexNumber::operator--() {
	--real;
	--imaginary;
	return *this;
}

//Arithmetic Postfix
ComplexNumber ComplexNumber::operator++(int) {
	ComplexNumber temp(*this);
	real++;
	imaginary++;
	return temp;
}

ComplexNumber ComplexNumber::operator--(int) {
	ComplexNumber temp(*this);
	real--;
	imaginary--;
	return temp;
}

//Relational Operators
bool ComplexNumber::operator==(const ComplexNumber& other) const {
	return (real == other.real && imaginary == other.imaginary);
}
bool ComplexNumber::operator!=(const ComplexNumber& other) const {
	return (real != other.real || imaginary != other.imaginary);
}

//Rotational Operator
ComplexNumber ComplexNumber::operator^(double angle) const {
	double r = ((real * cos(angle)) - (imaginary * sin(angle)));
	double i = ((real * sin(angle)) + (imaginary * cos(angle)));
	return ComplexNumber(r, i);
}

//Index operator[]
double ComplexNumber::operator[](int index) {
	switch (index) {
	case 0:
		return real;
	case 1:
		return imaginary;
	default:
		throw out_of_range("Index of ComplexNumber is out of range");
	}
}

//Modulus and Complex Conjugate
double ComplexNumber::operator~() const {
	return sqrt(real * real + imaginary * imaginary);
} // returns sqrt (a^2 + b^2)

ComplexNumber ComplexNumber::operator!() const {
	return ComplexNumber(real, -imaginary);
} // returns a - bi