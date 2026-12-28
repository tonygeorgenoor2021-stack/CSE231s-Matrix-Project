#pragma once
#include <string>
#include "Matrix.h"
using namespace std;

string formatNumber(double val);
string formatComplex(double re, double im);
Matrix parseMatrix(string text);
string formatMatrix(const Matrix& m);
void printMatrix(const Matrix& m);
