#include <iostream>
#include "Matrix.h"
using namespace std;

int main() {
    Matrix m(2, 2);
    m.set(0, 0, 1.0, 2.0);   // 1+2i
    m.set(0, 1, -2.5);       // -2.5
    m.set(1, 0, 4.0, -1.0);  // 4-i
    m.set(1, 1, 5.2, 0.0);

    cout << "Expected rows=2, cols=2, m(0,0)=1+2i, m(0,1)=-2.5+0i" << endl;
    cout << "Actual   rows=" << m.getRows()
         << ", cols=" << m.getCols()
         << ", m(0,0)=" << m.getReal(0, 0) << "+" << m.getImag(0, 0) << "i"
         << ", m(0,1)=" << m.getReal(0, 1) << "+" << m.getImag(0, 1) << "i" << endl;

    if (m.getRows() == 2 && m.getCols() == 2 && m.isSquare() &&
        m.getReal(0, 0) == 1.0 && m.getImag(0, 0) == 2.0 &&
        m.getReal(0, 1) == -2.5 && m.getImag(0, 1) == 0.0) {
        cout << "PASS" << endl;
    } else {
        cout << "FAIL" << endl;
    }
    return 0;
}
