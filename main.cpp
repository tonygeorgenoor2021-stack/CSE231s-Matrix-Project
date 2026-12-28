#include <iostream>
#include <string>
#include <cstdlib>
#include "Matrix.h"
#include "MatrixIO.h"
#include "BasicOps.h"
#include "MultiplyOps.h"
#include "DetOps.h"
#include "InverseOps.h"
using namespace std;

static string cleanLine(string s) {
    int start = 0;
    int end = (int)s.length() - 1;
    while (start <= end && (s[start] == ' ' || s[start] == '\t' || s[start] == '\r')) {
        start++;
    }
    while (end >= start && (s[end] == ' ' || s[end] == '\t' || s[end] == '\r')) {
        end--;
    }
    if (start > end) {
        return "";
    }
    return s.substr(start, end - start + 1);
}

static bool isNonNegativeInt(string s) {
    if (s.length() == 0) {
        return false;
    }
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] < '0' || s[i] > '9') {
            return false;
        }
    }
    return true;
}

int main() {
    string line1;
    if (!getline(cin, line1)) {
        cout << "ERROR" << endl;
        return 0;
    }

    Matrix m1 = parseMatrix(line1);
    if (!m1.isValid()) {
        cout << "ERROR" << endl;
        return 0;
    }

    string opLine;
    if (!getline(cin, opLine)) {
        cout << "ERROR" << endl;
        return 0;
    }
    opLine = cleanLine(opLine);
    if (opLine.length() != 1) {
        cout << "ERROR" << endl;
        return 0;
    }
    char op = opLine[0];

    if (op == '+' || op == '-' || op == '*' || op == '/') {
        string line2;
        if (!getline(cin, line2)) {
            cout << "ERROR" << endl;
            return 0;
        }
        Matrix m2 = parseMatrix(line2);
        if (!m2.isValid()) {
            cout << "ERROR" << endl;
            return 0;
        }

        Matrix res;
        switch (op) {
            case '+': res = addMatrix(m1, m2); break;
            case '-': res = subMatrix(m1, m2); break;
            case '*': res = multiplyMatrix(m1, m2); break;
            case '/': res = divideMatrix(m1, m2); break;
        }
        printMatrix(res);
    } else if (op == '^') {
        string pLine;
        if (!getline(cin, pLine)) {
            cout << "ERROR" << endl;
            return 0;
        }
        pLine = cleanLine(pLine);
        if (!isNonNegativeInt(pLine)) {
            cout << "ERROR" << endl;
            return 0;
        }
        int p = atoi(pLine.c_str());
        Matrix res = powerMatrix(m1, p);
        printMatrix(res);
    } else if (op == 'T' || op == 't') {
        Matrix res = transposeMatrix(m1);
        printMatrix(res);
    } else if (op == 'D' || op == 'd') {
        double detRe = 0.0, detIm = 0.0;
        bool ok = false;
        determinantMatrix(m1, detRe, detIm, ok);
        if (!ok) {
            cout << "ERROR" << endl;
        } else {
            cout << formatComplex(detRe, detIm) << endl;
        }
    } else if (op == 'I' || op == 'i') {
        Matrix res = inverseMatrix(m1);
        printMatrix(res);
    } else {
        cout << "ERROR" << endl;
    }

    return 0;
}
