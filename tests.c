#include <math.h>

double f1(double);
double f2(double);
double f3(double);
double ff1(double);
double ff2(double);
double ff3(double);

double f1(double x) {
    return sin(x);  // f1(x) = sin(x)
}

double ff1(double x) {
    return cos(x);  // f1'(x) = cos(x)
}

double f2(double x) {
    return x * x - 2;  // f2(x) = x² - 2
}

double ff2(double x) {
    return 2 * x;  // f2'(x) = 2x
}

double f3(double x) {
    return exp(-x);  // f3(x) = e⁻ˣ
}

double ff3(double x) {
    return -exp(-x);  // f3'(x) = -e⁻ˣ
}