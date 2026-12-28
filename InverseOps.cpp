// InverseOps.cpp - written by Student 6
// Implementation of real & complex matrix inverse (Gauss-Jordan) and division.
#include "InverseOps.h"
#include "MultiplyOps.h"
#include <cmath>
using namespace std;

Matrix inverseMatrix(const Matrix& a) {
    Matrix invalidMatrix;
    if (!a.isSquare()) {
        return invalidMatrix;
    }

    int n = a.getRows();
    double leftRe[MAX_SIZE][MAX_SIZE];
    double leftIm[MAX_SIZE][MAX_SIZE];
    double rightRe[MAX_SIZE][MAX_SIZE];
    double rightIm[MAX_SIZE][MAX_SIZE];

    // Build augmented matrix [A | I]
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            leftRe[i][j] = a.getReal(i, j);
            leftIm[i][j] = a.getImag(i, j);
            rightRe[i][j] = (i == j) ? 1.0 : 0.0;
            rightIm[i][j] = 0.0;
        }
    }

    for (int col = 0; col < n; col++) {
        // Find pivot row with largest complex magnitude
        int pivotRow = col;
        double maxMag = sqrt(leftRe[col][col] * leftRe[col][col] + leftIm[col][col] * leftIm[col][col]);
        for (int row = col + 1; row < n; row++) {
            double mag = sqrt(leftRe[row][col] * leftRe[row][col] + leftIm[row][col] * leftIm[row][col]);
            if (mag > maxMag) {
                maxMag = mag;
                pivotRow = row;
            }
        }

        if (maxMag < 1e-12) {
            return invalidMatrix;
        }

        if (pivotRow != col) {
            for (int j = 0; j < n; j++) {
                double t;
                t = leftRe[col][j]; leftRe[col][j] = leftRe[pivotRow][j]; leftRe[pivotRow][j] = t;
                t = leftIm[col][j]; leftIm[col][j] = leftIm[pivotRow][j]; leftIm[pivotRow][j] = t;
                t = rightRe[col][j]; rightRe[col][j] = rightRe[pivotRow][j]; rightRe[pivotRow][j] = t;
                t = rightIm[col][j]; rightIm[col][j] = rightIm[pivotRow][j]; rightIm[pivotRow][j] = t;
            }
        }

        // Divide pivot row by complex pivot (pRe + pIm*i)
        double pRe = leftRe[col][col];
        double pIm = leftIm[col][col];
        double denom = pRe * pRe + pIm * pIm;

        for (int j = 0; j < n; j++) {
            double lRe = (leftRe[col][j] * pRe + leftIm[col][j] * pIm) / denom;
            double lIm = (leftIm[col][j] * pRe - leftRe[col][j] * pIm) / denom;
            leftRe[col][j] = lRe;
            leftIm[col][j] = lIm;

            double rRe = (rightRe[col][j] * pRe + rightIm[col][j] * pIm) / denom;
            double rIm = (rightIm[col][j] * pRe - rightRe[col][j] * pIm) / denom;
            rightRe[col][j] = rRe;
            rightIm[col][j] = rIm;
        }

        // Eliminate all other rows in this column
        for (int row = 0; row < n; row++) {
            if (row != col) {
                double fRe = leftRe[row][col];
                double fIm = leftIm[row][col];
                for (int j = 0; j < n; j++) {
                    leftRe[row][j] -= (fRe * leftRe[col][j] - fIm * leftIm[col][j]);
                    leftIm[row][j] -= (fRe * leftIm[col][j] + fIm * leftRe[col][j]);

                    rightRe[row][j] -= (fRe * rightRe[col][j] - fIm * rightIm[col][j]);
                    rightIm[row][j] -= (fRe * rightIm[col][j] + fIm * rightRe[col][j]);
                }
            }
        }
    }

    Matrix result(n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            result.set(i, j, rightRe[i][j], rightIm[i][j]);
        }
    }
    return result;
}

Matrix divideMatrix(const Matrix& a, const Matrix& b) {
    Matrix invB = inverseMatrix(b);
    if (!invB.isValid()) {
        Matrix invalidMatrix;
        return invalidMatrix;
    }
    return multiplyMatrix(a, invB);
}
