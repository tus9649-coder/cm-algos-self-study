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

    cout << "\nStep Size (h) = " << h << endl;

    cout << "\n------------------------------------------------\n";
    cout << setw(8) << "i"
         << setw(15) << "x(i)"
         << setw(18) << "f(x)"
         << endl;

    cout << "------------------------------------------------\n";

    for (int i = 0; i <= n; i++)
    {
        double x = a + i * h;

        double fx;

        if (choice == 1)
            fx = f1(x);
        else
            fx = f2(x);

        int coeff;

        if (i == 0 || i == n)
            coeff = 1;
        else if (i % 3 == 0)
            coeff = 2;
        else
            coeff = 3;

        sum += coeff * fx;

        cout << setw(8) << i
             << setw(15) << fixed << setprecision(3) << x
             << setw(18) << fixed << setprecision(6) << fx
             << endl;
    }

    cout << "------------------------------------------------\n";

    return (3.0 * h / 8.0) * sum;
}

int main()
{
    int choice;
    int n;
    double a, b;

    string func1 = "e^(x^2)";
    string func2 = "1/(1+x^2)";

    cout << "=====================================\n";
    cout << "      SIMPSON'S 3/8 RULE\n";
    cout << "=====================================\n\n";

    cout << "Available Functions\n";
    cout << "1. f(x) = " << func1 << endl;
    cout << "2. f(x) = " << func2 << endl;

    cout << "\nEnter your choice (1 or 2): ";
    cin >> choice;

    if (choice == 1)
        cout << "Selected function : " << func1 << endl;
    else if (choice == 2)
        cout << "Selected function : " << func2 << endl;
    else
    {
        cout << "Invalid choice!" << endl;
        return 0;
    }

    cout << "\nEnter number of intervals: ";
    cin >> n;

    if (n % 3 != 0)
    {
        cout << "\nError: For Simpson's 3/8 Rule, the number of intervals must be a multiple of 3."
             << endl;
        return 0;
    }

    cout << "Enter lower limit: ";
    cin >> a;

    cout << "Enter upper limit: ";
    cin >> b;

    cout << "\nFormula Used:\n";
    cout << "I = (3h/8)[f(x0)+3f(x1)+3f(x2)+2f(x3)+...+f(xn)]\n";

    double I = integration(a, b, n, choice);

    cout << "\nApproximate Integral = "
         << fixed << setprecision(6)
         << I << endl;

    return 0;
}