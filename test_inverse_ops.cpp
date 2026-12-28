#include <iostream>
#include <string>
#include "Matrix.h"
#include "MatrixIO.h"
#include "InverseOps.h"
using namespace std;

int main() {
    Matrix a = parseMatrix("[1 -2.5;4 5.2]");
    string expected1 = "[0.3421 0.1645;-0.2632 0.0658]";
    string actual1 = formatMatrix(inverseMatrix(a));
    cout << "Test 1 (Real Inverse - Example 5)" << endl;
    cout << "Expected: " << expected1 << endl;
    cout << "Actual:   " << actual1 << endl;
    if (actual1 == expected1) cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    // Complex Division: C / C = Identity [1 0;0 1]
    Matrix c = parseMatrix("[1+i 2;i 3]");
    string actual2 = formatMatrix(divideMatrix(c, c));
    cout << "Test 2 (Complex Divide C / C)" << endl;
    cout << "Expected: [1 0;0 1]" << endl;
    cout << "Actual:   " << actual2 << endl;
    if (actual2 == "[1 0;0 1]") cout << "PASS" << endl;
    else cout << "FAIL" << endl;
    return 0;
}
