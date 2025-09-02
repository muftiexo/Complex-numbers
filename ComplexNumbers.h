#ifndef COMPLEX_NUMBERS_H
#define COMPLEX_NUMBERS_H

#include <iostream>

using namespace std;

class ComplexNumber{
private:
	double real, imaginary;

public:
	ComplexNumber();
	ComplexNumber(double, double); //default
	ComplexNumber(const ComplexNumber&); //copy
	~ComplexNumber();

	//Stream Operators
	friend ostream& operator<<(ostream& os, const ComplexNumber& c);
	friend istream& operator>>(istream& is, ComplexNumber& c);

	//Arithmetic Operators
	ComplexNumber operator+(const ComplexNumber& other) const;
	ComplexNumber operator-(const ComplexNumber& other) const;
	ComplexNumber operator*(const ComplexNumber& other) const;
	ComplexNumber operator/(const ComplexNumber& other) const;

	//Arithmetic Prefix
	ComplexNumber& operator++();
	ComplexNumber& operator--();

	//Arithmetic Postfix
	ComplexNumber operator++(int);
	ComplexNumber operator--(int); 

	//Relational Operators
	bool operator==(const ComplexNumber& other) const;
	bool operator!=(const ComplexNumber& other) const;

	//Rotational Operator
	ComplexNumber operator^(double angle) const;

	//Index operator[]
	double operator[](int index);

	//Modulus and Complex Conjugate
	double operator~() const; // returns sqrt (a^2 + b^2)
	ComplexNumber operator!() const; // returns a - bi
};

#endif