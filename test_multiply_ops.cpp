#include <iostream>
#include <string>
#include "Matrix.h"
#include "MatrixIO.h"
#include "MultiplyOps.h"
using namespace std;

int main() {
    Matrix a = parseMatrix("[1 -2.5;4 5.2]");
    string expected1 = "[-9 -15.5;24.8 17.04]";
    string actual1 = formatMatrix(powerMatrix(a, 2));
    cout << "Test 1 (Real Power - Example 2)" << endl;
    cout << "Expected: " << expected1 << endl;
    cout << "Actual:   " << actual1 << endl;
    if (actual1 == expected1) cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    // Complex multiply: [1+i 2;0 i] * [1-i 0;i 1] = [2+2i 2;-1 i]
    Matrix c1 = parseMatrix("[1+i 2;0 i]");
    Matrix c2 = parseMatrix("[1-i 0;i 1]");
    string expected2 = "[2+2i 2;-1 i]";
    string actual2 = formatMatrix(multiplyMatrix(c1, c2));
    cout << "Test 2 (Complex Multiply)" << endl;
    cout << "Expected: " << expected2 << endl;
    cout << "Actual:   " << actual2 << endl;
    if (actual2 == expected2) cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    Matrix m1 = parseMatrix("[1 -2.5 3;4 5.25 6;7 8 9.12]");
    Matrix m2 = parseMatrix("[3 4.2 10.2;12 -1 0]");
    Matrix badMul = multiplyMatrix(m1, m2);
    cout << "Test 3 (Incompatible Multiply - Example 8)" << endl;
    cout << "Expected: ERROR" << endl;
    cout << "Actual:   " << formatMatrix(badMul) << endl;
    if (!badMul.isValid()) cout << "PASS" << endl;
    else cout << "FAIL" << endl;
    return 0;
}
