#include <iostream>
#include <string>
#include "Matrix.h"
#include "MatrixIO.h"
#include "DetOps.h"
using namespace std;

int main() {
    Matrix a = parseMatrix("[1 -2.5;4 5.2]");
    string actualT = formatMatrix(transposeMatrix(a));
    cout << "Test 1 (Real Transpose - Example 3)" << endl;
    cout << "Expected: [1 4;-2.5 5.2]" << endl;
    cout << "Actual:   " << actualT << endl;
    if (actualT == "[1 4;-2.5 5.2]") cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    double detRe = 0.0, detIm = 0.0;
    bool ok = false;
    determinantMatrix(a, detRe, detIm, ok);
    cout << "Test 2 (Real Determinant - Example 4)" << endl;
    cout << "Expected: 15.2" << endl;
    cout << "Actual:   " << formatComplex(detRe, detIm) << endl;
    if (ok && formatComplex(detRe, detIm) == "15.2") cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    // Complex Determinant: det([1+i 2;i 3]) = (1+i)*3 - 2*i = 3+i
    Matrix c = parseMatrix("[1+i 2;i 3]");
    determinantMatrix(c, detRe, detIm, ok);
    cout << "Test 3 (Complex Determinant)" << endl;
    cout << "Expected: 3+i" << endl;
    cout << "Actual:   " << formatComplex(detRe, detIm) << endl;
    if (ok && formatComplex(detRe, detIm) == "3+i") cout << "PASS" << endl;
    else cout << "FAIL" << endl;
    return 0;
}
