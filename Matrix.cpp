#include "Matrix.h"

Matrix::Matrix() {
    rows = 0;
    cols = 0;
    valid = false;
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            realData[i][j] = 0.0;
            imagData[i][j] = 0.0;
        }
    }
}

Matrix::Matrix(int r, int c) {
    if (r > 0 && r <= MAX_SIZE && c > 0 && c <= MAX_SIZE) {
        rows = r;
        cols = c;
        valid = true;
    } else {
        rows = 0;
        cols = 0;
        valid = false;
    }

    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            realData[i][j] = 0.0;
            imagData[i][j] = 0.0;
        }
    }
}

int Matrix::getRows() const {
    return rows;
}

int Matrix::getCols() const {
    return cols;
}

double Matrix::getReal(int r, int c) const {
    return realData[r][c];
}

double Matrix::getImag(int r, int c) const {
    return imagData[r][c];
}

void Matrix::set(int r, int c, double re) {
    set(r, c, re, 0.0);
}

void Matrix::set(int r, int c, double re, double im) {
    if (r >= 0 && r < rows && c >= 0 && c < cols) {
        realData[r][c] = re;
        imagData[r][c] = im;
    }
}

bool Matrix::isValid() const {
    return valid;
}

void Matrix::setValid(bool v) {
    valid = v;
}

bool Matrix::isSquare() const {
    return valid && (rows == cols);
}
