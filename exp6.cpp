// newton divided difference formula
#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;
double newton(const vector<double> &v1, const vector<double> &v2, double num)
{
    int n = v1.size();
    vector<vector<double>> matrix(n, vector<double>(n, 0));
    // make difference table
    for (int i = 0; i < n; i++)
    {
        matrix[i][0] = v2[i];
    }

    for (int j = 1; j < n; j++)
    {
        for (int i = 0; i < n - j; i++)
        {
            matrix[i][j] = (matrix[i + 1][j - 1] - matrix[i][j - 1]) / (v1[i + j] - v1[i]);
        }
    }
    // interpolate the value
    double term = 1, result = 0;
    for (int i = 0; i < n; i++)
    {
        result += term * matrix[0][i];
        term *= num - v1[i];
    }
    cout << endl
         << "------------------- Divided Difference Table --------------------------" << endl;
    cout << setw(8) << "x"
         << setw(12) << "y"
         << setw(12) << "f[1]"
         << setw(12) << "f[2]"
         << setw(12) << "f[3]"
         << setw(12) << "f[4]" << endl;
    cout << "-----------------------------------------------------------------------" << endl;

    cout << fixed << setprecision(3);

    for (int i = 0; i < n; i++)
    {
        cout << setw(8) << v1[i];
        for (int j = 0; j < n - i; j++)
        {
            cout << setw(12) << matrix[i][j];
        }
        cout << endl;
    }

    return result;
}
int main()
{
    int n;
    cout << "Enter the number of data points : ";
    cin >> n;
    vector<double> xi(n);
    vector<double> fxi(n);
    for (int i = 0; i < n; i++)
    {
        double data;
        cout << "Enter x" << i << " : ";
        cin >> data;
        xi[i] = data;
        cout << "Enter y" << i << " : ";
        cin >> data;
        fxi[i] = data;
    }
    double num;
    cout << "Enter the number for which function value is to be interpolated : ";
    cin >> num;
    double ans = newton(xi, fxi, num);
    cout << "\nvalue of f(" << num << ") = " << ans << endl;
    return 0;
}