#include "BasicOps.h"

Matrix addMatrix(const Matrix& a, const Matrix& b) {
    Matrix invalidMatrix;
    if (!a.isValid() || !b.isValid()) {
        return invalidMatrix;
    }
    if (a.getRows() != b.getRows() || a.getCols() != b.getCols()) {
        return invalidMatrix;
    }

    Matrix result(a.getRows(), a.getCols());
    for (int i = 0; i < a.getRows(); i++) {
        for (int j = 0; j < a.getCols(); j++) {
            double re = a.getReal(i, j) + b.getReal(i, j);
            double im = a.getImag(i, j) + b.getImag(i, j);
            result.set(i, j, re, im);
        }
    }
    return result;
}

Matrix subMatrix(const Matrix& a, const Matrix& b) {
    Matrix invalidMatrix;
    if (!a.isValid() || !b.isValid()) {
        return invalidMatrix;
    }
    if (a.getRows() != b.getRows() || a.getCols() != b.getCols()) {
        return invalidMatrix;
    }

    Matrix result(a.getRows(), a.getCols());
    for (int i = 0; i < a.getRows(); i++) {
        for (int j = 0; j < a.getCols(); j++) {
            double re = a.getReal(i, j) - b.getReal(i, j);
            double im = a.getImag(i, j) - b.getImag(i, j);
            result.set(i, j, re, im);
        }
    }
    return result;
}
