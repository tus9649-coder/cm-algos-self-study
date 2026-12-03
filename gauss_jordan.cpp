//gauss jordan
#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

vector<double> scale(double num, vector<double> vec)
{
    for(auto &it : vec)
        it *= num;
    return vec;
}

vector<double>& scale_to(double num, vector<double>& vec)
{
    for(auto &it : vec)
        it *= num;
    return vec;
}

void subtract(vector<double>& vec1, vector<double> vec2)
{
    int i = 0;
    for(auto &it : vec1)
        it -= vec2[i++];
}

int main()
{
    int n;
    cout << "Enter the value of n : ";
    cin >> n;

    vector<vector<double>> vec(n, vector<double>(n));

    cout << "Enter matrix A :\n";
    for(auto& row : vec)
        for(auto& x : row)
            cin >> x;

    vector<double> bvec(n);

    cout << "Enter vector B :\n";
    for(auto& x : bvec)
        cin >> x;

    for(int i = 0; i < n; i++)
        vec[i].push_back(bvec[i]);

    const double EPS = 1e-9;

    // Gauss-Jordan
    for(int j = 0; j < n; j++)
    {
        // Find non-zero pivot
        int pivotRow = j;

        while(pivotRow < n &&
              fabs(vec[pivotRow][j]) < EPS)
            pivotRow++;

        if(pivotRow == n)
            continue; // singular column

        if(pivotRow != j)
            swap(vec[pivotRow], vec[j]);

        scale_to(1.0 / vec[j][j], vec[j]);

        for(int i = 0; i < n; i++)
        {
            if(i == j) continue;

            subtract(vec[i],
                     scale(vec[i][j], vec[j]));
        }
    }

    // Check system type
    bool infinite = false;

    for(int i = 0; i < n; i++)
    {
        bool allZero = true;

        for(int j = 0; j < n; j++)
        {
            if(fabs(vec[i][j]) > EPS)
            {
                allZero = false;
                break;

            }
        }

        if(allZero)
        {
            if(fabs(vec[i][n]) > EPS)
            {
                cout << "\nNo Solution\n";
                return 0;
            }

            infinite = true;
        }
    }

    if(infinite)
    {
        cout << "\nInfinitely Many Solutions\n";
        return 0;
    }

    cout << "\nSolutions are:\n";
    for(int i = 0; i < n; i++)
    {
        cout << "x" << i + 1 << " = "
             << vec[i][n] << endl;
    }

    return 0;
}
