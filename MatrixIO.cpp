#include "MatrixIO.h"
#include <iostream>
#include <sstream>
#include <cstdlib>
#include <cmath>
using namespace std;

static string trimSpaces(string s) {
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

static bool isValidRealToken(string token) {
    if (token.length() == 0) {
        return false;
    }
    int i = 0;
    if (token[0] == '+' || token[0] == '-') {
        i = 1;
    }
    bool hasDigit = false;
    bool hasDot = false;
    for (; i < (int)token.length(); i++) {
        char ch = token[i];
        if (ch >= '0' && ch <= '9') {
            hasDigit = true;
        } else if (ch == '.' && !hasDot) {
            hasDot = true;
        } else {
            return false;
        }
    }
    return hasDigit;
}


static bool parseComplexToken(string token, double& re, double& im) {
    re = 0.0;
    im = 0.0;
    if (token.length() == 0) {
        return false;
    }

    char last = token[token.length() - 1];
    if (last != 'i' && last != 'I') {
      
        if (!isValidRealToken(token)) {
            return false;
        }
        re = atof(token.c_str());
        im = 0.0;
        return true;
    }

    string body = token.substr(0, token.length() - 1);

    int splitPos = -1;
    for (int i = (int)body.length() - 1; i > 0; i--) {
        if (body[i] == '+' || body[i] == '-') {
            splitPos = i;
            break;
        }
    }

    if (splitPos == -1) {
      
        re = 0.0;
        if (body == "" || body == "+") {
            im = 1.0;
            return true;
        }
        if (body == "-") {
            im = -1.0;
            return true;
        }
        if (!isValidRealToken(body)) {
            return false;
        }
        im = atof(body.c_str());
        return true;
    } else {
       
        string realPart = body.substr(0, splitPos);
        string imagPart = body.substr(splitPos);

        if (!isValidRealToken(realPart)) {
            return false;
        }
        re = atof(realPart.c_str());

        if (imagPart == "+") {
            im = 1.0;
            return true;
        }
        if (imagPart == "-") {
            im = -1.0;
            return true;
        }
        if (!isValidRealToken(imagPart)) {
            return false;
        }
        im = atof(imagPart.c_str());
        return true;
    }
}

string formatNumber(double val) {
    double rounded = round(val * 10000.0) / 10000.0;
    if (fabs(rounded) < 1e-9) {
        rounded = 0.0;
    }
    ostringstream ss;
    ss << rounded;
    return ss.str();
}

string formatComplex(double re, double im) {
    double r = round(re * 10000.0) / 10000.0;
    double m = round(im * 10000.0) / 10000.0;
    if (fabs(r) < 1e-9) r = 0.0;
    if (fabs(m) < 1e-9) m = 0.0;

  
    if (m == 0.0) {
        return formatNumber(r);
    }

   
    if (r == 0.0) {
        if (m == 1.0) return "i";
        if (m == -1.0) return "-i";
        return formatNumber(m) + "i";
    }

    
    string out = formatNumber(r);
    if (m > 0.0) {
        out += "+";
        if (m == 1.0) out += "i";
        else out += formatNumber(m) + "i";
    } else {
        if (m == -1.0) out += "-i";
        else out += formatNumber(m) + "i";
    }
    return out;
}

Matrix parseMatrix(string text) {
    Matrix invalidMatrix;
    string s = trimSpaces(text);

    if (s.length() < 3 || s[0] != '[' || s[s.length() - 1] != ']') {
        return invalidMatrix;
    }

    string inner = s.substr(1, s.length() - 2);
    if (trimSpaces(inner).length() == 0) {
        return invalidMatrix;
    }

    double tempRe[MAX_SIZE][MAX_SIZE];
    double tempIm[MAX_SIZE][MAX_SIZE];
    int rowCount = 0;
    int expectedCols = -1;

    int pos = 0;
    int len = (int)inner.length();

    while (pos <= len) {
        int semiPos = pos;
        while (semiPos < len && inner[semiPos] != ';') {
            semiPos++;
        }

        string rowStr = trimSpaces(inner.substr(pos, semiPos - pos));
        if (rowStr.length() == 0 || rowCount >= MAX_SIZE) {
            return invalidMatrix;
        }

        int colCount = 0;
        int rPos = 0;
        int rLen = (int)rowStr.length();

        while (rPos < rLen) {
            while (rPos < rLen && (rowStr[rPos] == ' ' || rowStr[rPos] == '\t')) {
                rPos++;
            }
            if (rPos >= rLen) {
                break;
            }
            int tokStart = rPos;
            while (rPos < rLen && rowStr[rPos] != ' ' && rowStr[rPos] != '\t') {
                rPos++;
            }
            string token = rowStr.substr(tokStart, rPos - tokStart);
            double re = 0.0, im = 0.0;
            if (!parseComplexToken(token, re, im) || colCount >= MAX_SIZE) {
                return invalidMatrix;
            }
            tempRe[rowCount][colCount] = re;
            tempIm[rowCount][colCount] = im;
            colCount++;
        }

        if (colCount == 0) {
            return invalidMatrix;
        }
        if (expectedCols == -1) {
            expectedCols = colCount;
        } else if (colCount != expectedCols) {
            return invalidMatrix;
        }

        rowCount++;
        if (semiPos == len) {
            break;
        }
        pos = semiPos + 1;
    }

    Matrix result(rowCount, expectedCols);
    for (int i = 0; i < rowCount; i++) {
        for (int j = 0; j < expectedCols; j++) {
            result.set(i, j, tempRe[i][j], tempIm[i][j]);
        }
    }
    return result;
}

string formatMatrix(const Matrix& m) {
    if (!m.isValid()) {
        return "ERROR";
    }
    string out = "[";
    for (int i = 0; i < m.getRows(); i++) {
        for (int j = 0; j < m.getCols(); j++) {
            out += formatComplex(m.getReal(i, j), m.getImag(i, j));
            if (j < m.getCols() - 1) {
                out += " ";
            }
        }
        if (i < m.getRows() - 1) {
            out += ";";
        }
    }
    out += "]";
    return out;
}

void printMatrix(const Matrix& m) {
    cout << formatMatrix(m) << endl;
}
