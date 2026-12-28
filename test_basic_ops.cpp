#include <iostream>
#include <string>
#include "Matrix.h"
#include "MatrixIO.h"
#include "BasicOps.h"
using namespace std;

int main() {
    Matrix a = parseMatrix("[1 -2.5 3;4 5.25 6;7 8 9.12]");
    Matrix b = parseMatrix("[3 4.2 10.2;12 -1 0;67 2 13]");
    string expected1 = "[4 1.7 13.2;16 4.25 6;74 10 22.12]";
    string actual1 = formatMatrix(addMatrix(a, b));
    cout << "Test 1 (Real Add - Example 1)" << endl;
    cout << "Expected: " << expected1 << endl;
    cout << "Actual:   " << actual1 << endl;
    if (actual1 == expected1) cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    Matrix c1 = parseMatrix("[1+2i 3-i;4i 2]");
    Matrix c2 = parseMatrix("[2-i 1+i;-2i 5+3i]");
    string expected2 = "[3+i 4;2i 7+3i]";
    string actual2 = formatMatrix(addMatrix(c1, c2));
    cout << "Test 2 (Complex Add)" << endl;
    cout << "Expected: " << expected2 << endl;
    cout << "Actual:   " << actual2 << endl;
    if (actual2 == expected2) cout << "PASS" << endl;
    else cout << "FAIL" << endl;
    return 0;
}
