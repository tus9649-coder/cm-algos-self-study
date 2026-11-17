#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

double f1(double x)
{
    return exp(x * x);
}

double f2(double x)
{
    return 1.0 / (1.0 + x * x);
}

double integration(double a, double b, int n, int choice)
{
    double h = (b - a) / n;
    double sum = 0.0;

    cout << "\n-----------------------------------------\n";
    cout << setw(5) << "i"
         << setw(15) << "x"
         << setw(20) << "f(x)" << endl;
    cout << "-----------------------------------------\n";

    for (int i = 0; i <= n; i++)
    {
        double x = a + i * h;

        double fx;

        if (choice == 1)
            fx = f1(x);
        else
            fx = f2(x);

        cout << setw(5) << i
             << setw(15) << fixed << setprecision(3) << x
             << setw(20) << fixed << setprecision(6) << fx
             << endl;

        if (i == 0 || i == n)
            sum += fx;
        else
            sum += 2 * fx;
    }

    double ans = (h / 2.0) * sum;
    return ans;
}

int main()
{
    int choice;
    int n;
    double a, b;

    string func1 = "e^(x^2)";
    string func2 = "1/(1+x^2)";
    string formula =
        "I = h/2 * [f(x0) + 2(f(x1)+f(x2)+...+f(x(n-1))) + f(xn)]";

    cout << "=====================================\n";
    cout << " COMPOSITE TRAPEZOIDAL INTEGRATION\n";
    cout << "=====================================\n\n";

    cout << "Available Functions:\n";
    cout << "1. f(x) = " << func1 << endl;
    cout << "2. f(x) = " << func2 << endl;

    cout << "\nEnter your choice (1 or 2): ";
    cin >> choice;

    if (choice != 1 && choice != 2)
    {
        cout << "\nInvalid Choice!" << endl;
        return 0;
    }

    cout << "\nSelected Function: ";
    if (choice == 1)
        cout << func1 << endl;
    else
        cout << func2 << endl;

    cout << "\nEnter number of intervals: ";
    cin >> n;

    cout << "Enter lower limit: ";
    cin >> a;

    cout << "Enter upper limit: ";
    cin >> b;

    cout << "\nUsing Trapezoidal Formula:\n";
    cout << formula << endl;

    double I = integration(a, b, n, choice);

    cout << "\n-----------------------------------------\n";
    cout << "Approximate Integral = " << I << endl;
    cout << "-----------------------------------------\n";

    return 0;
}