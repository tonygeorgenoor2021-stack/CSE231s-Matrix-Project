#pragma once

const int MAX_SIZE = 100;

class Matrix {
private:
    double realData[MAX_SIZE][MAX_SIZE];
    double imagData[MAX_SIZE][MAX_SIZE];
    int rows;
    int cols;
    bool valid;

public:
    Matrix();
    Matrix(int r, int c);

    int getRows() const;
    int getCols() const;
    double getReal(int r, int c) const;
    double getImag(int r, int c) const;
    void set(int r, int c, double re);
    void set(int r, int c, double re, double im);

    bool isValid() const;
    void setValid(bool v);
    bool isSquare() const;
};
