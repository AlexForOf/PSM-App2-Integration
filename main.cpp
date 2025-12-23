#include <iostream>
#include <cmath>
#include <functional>

using namespace std;

double integrateRectangles(function<double(double)> f, double a, double b, int n)
{
 double deltaX = (b - a) / n;
 double sum = 0.0;

 for (int i = 0; i < n; ++i)
 {
  double x_mid = a + (i + 0.5) * deltaX;
  sum += f(x_mid) * deltaX;
 }

 return sum;
}

double integrateTrapezoidal(function<double(double)> f, double a, double b, int n)
{
 double deltaX = (b - a) / n;
 double sum = f(a) + f(b);

 for (int i = 1; i <= n - 1; ++i)
 {
  double xi = a + i * deltaX;
  sum += 2 * f(xi);
 }

 return sum * (deltaX / 2.0);
}

double integrateSimpsons(function<double(double)> f, double a, double b, int n)
{
 if (n % 2 != 0)
 {
  cout << "Simpson's method requires n to be even, but n is: " << n << endl;
  return 0.0;
 }

 double deltaX = (b - a) / n;
 double sum = f(a) + f(b);

 for (int i = 1; i <= n - 1; ++i)
 {
  double xi = a + i * deltaX;
  sum += i % 2 == 0 ? 2 * f(xi) : 4 * f(xi);
 }
 return sum * (deltaX / 3.0);
}

int main()
{
 auto func = [](double x)
 { return sin(x); };
 double a = 0.0;
 double b = M_PI;
 int n;

 cout << "========================================" << endl;
 cout << "   Numerical Integration Solver" << endl;
 cout << "   Integrating sin(x) from 0 to PI" << endl;
 cout << "   Exact Answer: 2.000000" << endl;
 cout << "========================================" << endl;

 cout << "Enter number of intervals (n) (must be even): ";
 cin >> n;

 double resRect = integrateRectangles(func, a, b, n);
 double resTrap = integrateTrapezoidal(func, a, b, n);
 double resSimp = integrateSimpsons(func, a, b, n);

 cout << "\nResults for n = " << n << ":" << endl;
 cout << "========================================" << endl;
 cout << "Rectangles:  x = " << resRect << " (Error: " << abs(2.0 - resRect) << ")" << endl;
 cout << "Trapezoidal: x = " << resTrap << " (Error: " << abs(2.0 - resTrap) << ")" << endl;
 cout << "Simpson's:   x = " << resSimp << " (Error: " << abs(2.0 - resSimp) << ")" << endl;
 cout << "========================================" << endl;

 cout << "Execution ended." << " Press any key to close the app..." << endl;
 cin.ignore();
 cin.get();

 return 0;
}