#include <iostream>
#include <string>
#include "Matrix.h"
#include "MatrixIO.h"
using namespace std;

int main() {
    // Test 1: Complex matrix parsing & formatting
    string input = "[1+2i -2.5;4i 5.2-i]";
    Matrix m = parseMatrix(input);
    string actual = formatMatrix(m);
    cout << "Test 1 (Complex matrix)" << endl;
    cout << "Expected: " << input << endl;
    cout << "Actual:   " << actual << endl;
    if (m.isValid() && actual == input) cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    // Test 2: Example 6 (inconsistent columns)
    Matrix bad = parseMatrix("[1 -2.5 10;4 5.2]");
    cout << "Test 2 (Invalid matrix - Example 6)" << endl;
    cout << "Expected: ERROR" << endl;
    cout << "Actual:   " << formatMatrix(bad) << endl;
    if (!bad.isValid() && formatMatrix(bad) == "ERROR") cout << "PASS" << endl;
    else cout << "FAIL" << endl;
    return 0;
}
