#include "DetOps.h"
#include <cmath>
using namespace std;

Matrix transposeMatrix(const Matrix& a) {
    Matrix invalidMatrix;
    if (!a.isValid()) {
        return invalidMatrix;
    }

    Matrix result(a.getCols(), a.getRows());
    for (int i = 0; i < a.getRows(); i++) {
        for (int j = 0; j < a.getCols(); j++) {
            result.set(j, i, a.getReal(i, j), a.getImag(i, j));
        }
    }
    return result;
}

void determinantMatrix(const Matrix& a, double& detRe, double& detIm, bool& ok) {
    detRe = 0.0;
    detIm = 0.0;
    if (!a.isSquare()) {
        ok = false;
        return;
    }

    int n = a.getRows();
    double re[MAX_SIZE][MAX_SIZE];
    double im[MAX_SIZE][MAX_SIZE];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            re[i][j] = a.getReal(i, j);
            im[i][j] = a.getImag(i, j);
        }
    }

    detRe = 1.0;
    detIm = 0.0;

    for (int col = 0; col < n; col++) {
        // Partial pivoting using complex magnitude sqrt(re^2 + im^2)
        int pivotRow = col;
        double maxMag = sqrt(re[col][col] * re[col][col] + im[col][col] * im[col][col]);
        for (int row = col + 1; row < n; row++) {
            double mag = sqrt(re[row][col] * re[row][col] + im[row][col] * im[row][col]);
            if (mag > maxMag) {
                maxMag = mag;
                pivotRow = row;
            }
        }

        if (maxMag < 1e-12) {
            detRe = 0.0;
            detIm = 0.0;
            ok = true;
            return;
        }

        if (pivotRow != col) {
            for (int j = 0; j < n; j++) {
                double tRe = re[col][j];
                re[col][j] = re[pivotRow][j];
                re[pivotRow][j] = tRe;

                double tIm = im[col][j];
                im[col][j] = im[pivotRow][j];
                im[pivotRow][j] = tIm;
            }
            detRe = -detRe;
            detIm = -detIm;
        }

        // det = det * pivot
        double pRe = re[col][col];
        double pIm = im[col][col];
        double newDetRe = detRe * pRe - detIm * pIm;
        double newDetIm = detRe * pIm + detIm * pRe;
        detRe = newDetRe;
        detIm = newDetIm;

        double pDenom = pRe * pRe + pIm * pIm;

        // Eliminate entries below the pivot
        for (int row = col + 1; row < n; row++) {
            // factor = A[row][col] / pivot
            double fRe = (re[row][col] * pRe + im[row][col] * pIm) / pDenom;
            double fIm = (im[row][col] * pRe - re[row][col] * pIm) / pDenom;
            for (int j = col; j < n; j++) {
                double subRe = fRe * re[col][j] - fIm * im[col][j];
                double subIm = fRe * im[col][j] + fIm * re[col][j];
                re[row][j] -= subRe;
                im[row][j] -= subIm;
            }
        }
    }

    ok = true;
}
