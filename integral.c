#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>

typedef double afunc(double);

int main_cnt = 0;

extern double f1(double x);
extern double f2(double x);
extern double f3(double x);
extern double ff1(double x);  
extern double ff2(double x);  
extern double ff3(double x);  

double root(afunc *f, afunc *g, double a, double b, double eps, afunc *f_der, afunc *g_der);
double integ_n(afunc *f, double a, double b, int n);
double integral(afunc *f, double a, double b, double eps);

// Функция для нахождения корня уравнения f(x) = g(x) на интервале [a,b]
double root(afunc *f, afunc *g, double a, double b, double eps, afunc *f_der, afunc *g_der) {
   int iter_counter = 0;
   double fa = f(a) - g(a);
   double fb = f(b) - g(b);
   
   bool sign1 = (fa < fb); 
   bool sign2 = ((f((a + b)/2) - g((a + b)/2)) > (fa + fb)/2); 
   bool flag = (sign1 != sign2); 
   
   int use_newton_a = (flag) ? 1 : 0;

   double xa = a, xb = b;
   while (fabs(xb - xa) > eps) {
      if (use_newton_a) {
         // Метод Ньютона для xa, метод секущих для xb
         double h_xa = f(xa) - g(xa);
         double h_der_xa = f_der(xa) - g_der(xa);
         xa = xa - h_xa / h_der_xa;
         double h_xb = f(xb) - g(xb);
         xb = xb - h_xb * (xb - xa) / (h_xb - (f(xa) - g(xa)));
      } else {
         // Метод Ньютона для xb, метод секущих для xa
         double h_xb = f(xb) - g(xb);
         double h_der_xb = f_der(xb) - g_der(xb);
         xb = xb - h_xb / h_der_xb;
         double h_xa = f(xa) - g(xa);
         xa = xa - h_xa * (xb - xa) / ((f(xb) - g(xb)) - h_xa);
      }
      iter_counter++;
   }

   if (main_cnt)
      printf("Iterations: %d\n", iter_counter);
   return (xa + xb) / 2;
}

// Функция для вычисления интеграла методом прямоугольников с n разбиениями
double integ_n(afunc *f, double a, double b, int n) {
   double h = (b - a) / n;  
   double integ = 0;
   for (int i = 0; i < n; i++) {
      integ += f(a + ((double)i + 0.5) * h);
   }
   integ = integ * h; 
   return integ;
}

// Функция для вычисления интеграла с заданной точностью eps
double integral(afunc *f, double a, double b, double eps) {
   double p = (double)1 / 3;  
   int n = 10;  
   double In = integ_n(f, a, b, n);
   double I2n = integ_n(f, a, b, 2 * n);
   while (fabs(I2n - In) * p > eps) {
      In = I2n;
      n *= 2;
      I2n = integ_n(f, a, b, 2 * n);
   }
   return I2n;
}

//Вычисляет площадь между тремя кривыми f1, f2 и f3
void comp_area() {
    const double eps1 = 1e-6;
    const double eps2 = 1e-6;

    double a = root(f1, f2, 1.2, 1.3, eps1, ff1, ff2);
    double b = root(f3, f2, 0.6, 0.7, eps1, ff3, ff2);
    double c = root(f1, f3, -2.6, -2.4, eps1, ff1, ff3);

    double area = integral(f1, c, a, eps2) 
                - integral(f2, b, a, eps2) 
                - integral(f3, c, b, eps2);

    printf("Area between curves: %.6lf\n", area);
}

// Выводит справочную информацию
void print_help() {
    printf("Usage: integral [options]\n");
    printf("Options:\n");
    printf("\t-r, --root\t\tFind intersection points of functions\n");
    printf("\t-h, --help\t\tShow this help message\n");
    printf("\t-i, --iterations\tShow iteration counts for root-finding\n");
    printf("\t-R, --test-root\t\tTest root-finding (format: f:g:a:b:eps:expected)\n");
    printf("\t-I, --test-integral\tTest integration (format: f:a:b:eps:expected)\n");
}

// Выводит точки пересечения всех пар функций
void print_intersections() {
    printf("Intersection points:\n");
    printf("f1 & f2: %.6lf\n", root(f1, f2, 1.2, 1.3, 1e-5, ff1, ff2));
    printf("f2 & f3: %.6lf\n", root(f2, f3, 0.6, 0.7, 1e-5, ff2, ff3));
    printf("f1 & f3: %.6lf\n", root(f1, f3, -2.6, -2.4, 1e-5, ff1, ff3));
}

// Функция root с заданными параметрами
void test_root(const char* arg) {
    int f, g;
    double a, b, eps, expected, result;
    afunc* funcs[3] = {f1, f2, f3};
    afunc* derivs[3] = {ff1, ff2, ff3};

    if (sscanf(arg, "%d:%d:%lf:%lf:%lf:%lf", &f, &g, &a, &b, &eps, &expected) != 6) {
        fprintf(stderr, "Invalid format for --test-root\n");
        return;
    }

    result = root(funcs[f - 1], funcs[g - 1], a, b, eps, derivs[f - 1], derivs[g - 1]);
    printf("%lf %lf %lf\n", result, fabs(result - expected), fabs((result - expected) / expected));
}

// Функция integral с заданными параметрами
void test_integration(const char* arg) {
    int f;
    double a, b, eps, expected, result;

    if (sscanf(arg, "%d:%lf:%lf:%lf:%lf", &f, &a, &b, &eps, &expected) != 5) {
        fprintf(stderr, "Invalid format for --test-integral\n");
        return;
    }

    afunc* func = (f == 1) ? f1 : (f == 2) ? f2 : f3;
    result = integral(func, a, b, eps);

    printf("%lf %lf %lf\n", result, fabs(result - expected), fabs((result - expected) / expected));
}

void enable_iter() {
    main_cnt = 1;
}
// Выводит количество итераций
void print_iter() {
    printf("Intersection points with iteration counts:\n");
    printf("f1 & f2:\n");
    root(f1, f2, 1.2, 1.3, 1e-6, ff1, ff2);
    printf("f2 & f3:\n");
    root(f2, f3, 0.6, 0.7, 1e-6, ff2, ff3);
    printf("f1 & f3:\n");
    root(f1, f3, -2.6, -2.4, 1e-6, ff1, ff3);
}

int main(int argc, char* argv[]) {
    if (argc == 1) {
        comp_area();
        return 0;
    }

    // Обработка аргументов командной строки
    for (int i = 1; i < argc; i++) {  
        char* param = argv[i];

        if (strcmp(param, "--help") == 0 || strcmp(param, "-h") == 0) {
            print_help();
        } 
        else if (strcmp(param, "--root") == 0 || strcmp(param, "-r") == 0) {
            print_intersections();
        } 
        else if (strcmp(param, "--test-root") == 0 || strcmp(param, "-R") == 0) {
            if (i + 1 >= argc) {
                fprintf(stderr, "Error: Missing arguments for --test-root\n");
                return 1;
            }
            test_root(argv[++i]);  
        } 
        else if (strcmp(param, "--iterations") == 0 || strcmp(param, "-i") == 0) {
            enable_iter();
            print_iter();
        } 
        else if (strcmp(param, "--test-integral") == 0 || strcmp(param, "-I") == 0) {
            if (i + 1 >= argc) {
                fprintf(stderr, "Error: Missing arguments for --test-integral\n");
                return 1;
            }
            test_integration(argv[++i]);  
        } 
        else {
            fprintf(stderr, "Error: Unknown option '%s'\n", param);
            print_help();
            return 1;
        }
    }

    return 0;
}
