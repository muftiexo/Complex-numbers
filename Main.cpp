#include "ComplexNumbers.h"
#include <iostream>
#include <cmath>
#include <sstream>
#include <math.h>

int totalTests = 0;
int passTest = 0;

double roundToNearestInt(double value) {
	return round(value);
}

void testComplexNumber() {

	cout << "\n---Test Addition---" << endl;
	totalTests++;

	ComplexNumber c1(4, 6), c2(2, 1);
	ComplexNumber addition = c1 + c2;
	ComplexNumber expectedadd(6, 7);

	bool condition1 = (addition == expectedadd);

	string result1 = condition1 ? "Pass!" : "Fail!";

	if (condition1) { passTest++; }

	cout << "Result: " << addition << " = Expected: " << expectedadd << " => " << result1 << endl;

	cout << "\n---Test Substraction---" << endl;
	totalTests++;

	ComplexNumber substraction = c1 - c2;
	ComplexNumber expectedsub(2, 5);

	bool condition2 = (substraction == expectedsub);

	string result2 = condition2 ? "Pass!" : "Fail!";

	if (condition2) { passTest++; }

	cout << "Result: " << substraction << " = Expected: " << expectedsub << " => " << result2 << endl;

	cout << "\n---Test Multiplication---" << endl;
	totalTests++;

	ComplexNumber multiplication = c1 * c2;
	ComplexNumber expectedmul(2, 16);

	bool condition3 = (multiplication == expectedmul);

	string result3 = condition3 ? "Pass!" : "Fail!";

	if (condition3) { passTest++; }

	cout << "Result: " << multiplication << " = Expected: " << expectedmul << " => " << result3 << endl;

	cout << "\n---Test Division---" << endl;
	totalTests++;

	ComplexNumber division = c1 / c2; //(a+bi)/(c+di) = [((ac + bd) + i(bc - ad))/(c^2+d^2)]
	ComplexNumber expecteddiv(2.8, 1.6);

	bool condition4 = (division == expecteddiv);

	string result4 = condition4 ? "Pass!" : "Fail!";

	if (condition4) { passTest++; }

	cout << "Result: " << division << " = Expected: " << expecteddiv << " => " << result4 << endl;

	cout << "\n---Test Equality and Inequality---" << endl;
	totalTests++;

	ComplexNumber c3(4, 6);
	bool equalityTest = (c1 == c3);
	bool inequalityTest = (c1 != c2);

	bool condition5 = (equalityTest && inequalityTest);

	string result5 = condition5 ? "Pass!" : "Fail!";

	if (condition5) { passTest++; }

	cout << c1 << " is equal to " << c3 << " and " << c1 << " is not equal to " << c2 << " => " << result5 << endl;

	cout << "\n---Test Increment/Decrement---" << endl;
	totalTests++;

	ComplexNumber cIncrements(0, 0);
	cout << "Initial value: " << cIncrements << endl;

	cout << "PreIncremented: " << ++cIncrements << endl; //(1,1)

	cout << "Post Incremented: " << cIncrements++ << endl; // Now (2,2)

	cout << "PostDecrememnted: " << cIncrements-- << endl; //Now (1,1)

	cout << "PreDecremented: " << --cIncrements << endl; //  now (0,0)

	bool condition6 = (cIncrements == ComplexNumber(0, 0));

	string result6 = condition6 ? "Pass!" : "Fail!";

	if (condition6) { passTest++; }

	cout << cIncrements << " is equal to ComplexNumber(0,0) => " << result6 << endl;

	cout << "\n---Test Rotation---" << endl;
	totalTests++;

	ComplexNumber cRotation(3, 4);
	ComplexNumber rotate = cRotation ^ (3.141592653589793238462643383279502884 / 2.0);

	double roundedReal = roundToNearestInt(rotate[0]);
	double roundedImag = roundToNearestInt(rotate[1]);

	ComplexNumber rotate1(roundedReal, roundedImag);

	ComplexNumber expectedRotation(-4, 3);

	bool condition7 = (rotate1 == expectedRotation);
	string result7 = condition7 ? "Pass!" : "Fail!";

	if (condition7) passTest++;

	cout << "Result: " << rotate1 << " = Expected: " << expectedRotation << " => " << result7 << endl;

	cout << "\n---Test Index Operator---" << endl;
	totalTests++;

	ComplexNumber cIndex(9.5, -6.3);
	bool index = ((cIndex[0] == 9.5) && (cIndex[1] == -6.3));

	bool condition8 = index;
	string result8 = condition8 ? "Pass!" : "Fail!";

	if (condition8) passTest++;

	cout << "At Index[0], the real value is: " << cIndex[0] << ", at Index[1], the imaginary value is: " <<
		cIndex[1] << " = Expected: (9.5, -6.3) => " << result8 << endl;

	cout << "\n---Test Index Operator Exception Handling---" << endl;
	totalTests++;

	try {
		double invalidValue = cIndex[2];
		cout << "No exception thrown for invalid index access!" << endl;
		string resultEx = "Fail!";
	}
	catch (const out_of_range& e) {
		cout << "Exception caught for invalid index: " << e.what() << endl;
		passTest++;
		string resultEx = "Pass!";
		cout << "Result: " << resultEx << " => Expected: Exception thrown for invalid index." << endl;
	}

	cout << "\n---Test Modulus---" << endl;
	totalTests++;

	ComplexNumber cModulus(3, 4);
	double modulusValue = ~cModulus; // => 5
	bool condition9 = (modulusValue == 5.0);
	string result9 = condition9 ? "Pass!" : "Fail!";

	if (condition9) passTest++;

	cout << "The modulus of (3 + 4i) is: " << modulusValue << " and is equal to the expected value of 5 => " << result9 << endl;

	cout << "\n---Test Conjugate---" << endl;
	totalTests++;

	ComplexNumber cConjugate(2.5, -3.0);
	ComplexNumber conjugateValue = !cConjugate;

	bool condition10 = (conjugateValue == ComplexNumber(2.5, 3.0));
	string result10 = condition10 ? "Pass!" : "Fail!";

	if (condition10) passTest++;

	cout << "The Conjugate of " << cConjugate<< " is " << conjugateValue << ". This is expected to be (2.5 + 3.0i) => " << result10 << endl;

	
	cout << "---Test Stream Operators---" << endl;
	totalTests++;

	// operator<<
	ComplexNumber cInputOutput(2, -3.5);
	ostringstream oss;
	oss << cInputOutput; 

	cout << "Debug: oss.str() = \"" << oss.str() << "\"" << endl;

	bool checkOutput = (oss.str().find("2 - 3.5i") != string::npos); //If .find return an index where it occurs, if not found returns constant npos.

	// operator>>
	istringstream iss("4.2 -5.1");
	ComplexNumber cInput;
	iss >> cInput;
	bool checkInput = (cInput == ComplexNumber(4.2, -5.1));

	bool condition11 = (checkOutput && checkInput);
	string result11 = condition11 ? "Pass!" : "Fail!";

	if (condition11) passTest++;

	cout << "operator<< => \"" << oss.str() << "\"; operator>> => " << cInput << " => " << result11 << endl;
}

void testMandelbrot() {
	cout << "\n--- Test Mandelbrot Iteration ---" << endl;
	totalTests++;

	ComplexNumber zOriginal(0, 0);
	ComplexNumber C(-0.8, 0.156);
	int n = 5;
	ComplexNumber zCopy = zOriginal;

	// Perform n iterations: z = z^2 + C
	for (int i = 0; i < n; i++) {
		zCopy = (zCopy * zCopy) + C;
	}

	// Round to 2 decimals.
	double computedReal = round(zCopy[0] * 100) / 100.0;
	double computedImag = round(zCopy[1] * 100) / 100.0;

	// Expected values.
	double expectedReal = -0.76;
	double expectedImag = 0.22;

	bool condition = (computedReal == expectedReal && computedImag == expectedImag);
	string result = condition ? "Pass!" : "Fail!";

	if (condition) { passTest++; }

	cout << "After " << n << " iterations, The Complex Numeber is equal to (" << computedReal << ", " << computedImag << ") which is equal to the expected complex number: (" << expectedReal << ", " << expectedImag
		<< ") => " << result << endl;
}

int main(){
   
	testComplexNumber();
	testMandelbrot();

	cout << "\nTotal Tests: " << totalTests << endl;
	cout << "Tests Passed: " << passTest << " | Failed: " << (totalTests - passTest) << endl;


	return 0;





}
