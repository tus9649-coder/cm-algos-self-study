#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <stdlib.h>
using namespace std;

double dot(vector<double> &v1, vector<double> &v2)
{
    double sum = 0;

    for (int i = 0; i < v1.size(); i++)
        sum += v1[i] * v2[i];

    return sum;
}

vector<double> multiply(vector<vector<double>> &matrix, vector<double> &vec)
{
    vector<double> y;

    for (int i = 0; i < matrix.size(); i++)
    {
        double temp = dot(matrix[i], vec);
        y.push_back(temp);
    }

    return y;
}

void input(vector<vector<double>> &matrix, int n)
{
    for (int i = 0; i < n; i++)
    {
        vector<double> newRow(n);

        for (int j = 0; j < n; j++)
        {
            cin >> newRow[j];
        }

        matrix.push_back(newRow);
    }
}

double power(vector<vector<double>> &matrix)
{
    int n = matrix.size();

    vector<double> guess, oldguess;
    double lemda0 = 0, lemda1 = 0;

    if (n == 3)
    {
        guess = {1, 1, 1};
        oldguess = guess;
    }
    else
    {
        guess = {1, 1};
        oldguess = guess;
    }

    do
    {
        lemda0 = lemda1;

        guess = multiply(matrix, guess);

        if (n == 2)
            lemda1 = dot(oldguess, guess) / dot(oldguess, oldguess);
        else
            lemda1 = dot(oldguess, guess) / dot(oldguess, oldguess);
        if (fabs(lemda1) < 1e-12)
        {
            cout << "Power method failed: dominant eigenvalue is zero.\n";
            exit(0);
        }
        double maxi = fabs(guess[0]);

        for (int i = 1; i < guess.size(); i++)
            maxi = max(maxi, fabs(guess[i]));

        for (auto &it : guess)
            it /= maxi;

        oldguess = guess;

    } while (fabs(lemda1 - lemda0) > 1e-6);

    return lemda1;
}

int main()
{
    vector<vector<double>> matrix;
    vector<double> vec;
    int choice;

    cout << "Which matrix eigen vector to find :\n";
    cout << "1) 2*2 \n";
    cout << "2) 3*3 \n";

    cin >> choice;

    double lemda;

    switch (choice)
    {

    case 1:
        cout << "Enter 2*2 matrix\n";
        input(matrix, 2);
        lemda = power(matrix);
        break;

    case 2:
        cout << "Enter 3*3 matrix\n";
        input(matrix, 3);
        lemda = power(matrix);
        break;

    default:
        cout << "Invalid choice \n";
        break;
    }

    cout << "Lemda = " << fixed << setprecision(6) << lemda << endl;

    return 0;
}