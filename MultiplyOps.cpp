#include "MultiplyOps.h"

Matrix multiplyMatrix(const Matrix& a, const Matrix& b) {
    Matrix invalidMatrix;
    if (!a.isValid() || !b.isValid()) {
        return invalidMatrix;
    }
    if (a.getCols() != b.getRows()) {
        return invalidMatrix;
    }

    int r = a.getRows();
    int c = b.getCols();
    int common = a.getCols();

    Matrix result(r, c);
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            double sumRe = 0.0;
            double sumIm = 0.0;
            for (int k = 0; k < common; k++) {
                
                double aRe = a.getReal(i, k);
                double aIm = a.getImag(i, k);
                double bRe = b.getReal(k, j);
                double bIm = b.getImag(k, j);
                sumRe += (aRe * bRe - aIm * bIm);
                sumIm += (aRe * bIm + aIm * bRe);
            }
            result.set(i, j, sumRe, sumIm);
        }
    }
    return result;
}

Matrix powerMatrix(const Matrix& a, int power) {
    Matrix invalidMatrix;
    if (!a.isSquare() || power < 0) {
        return invalidMatrix;
    }

    int n = a.getRows();
    Matrix result(n, n);
    for (int i = 0; i < n; i++) {
        result.set(i, i, 1.0, 0.0);
    }

    for (int p = 0; p < power; p++) {
        result = multiplyMatrix(result, a);
    }
    return result;
}
