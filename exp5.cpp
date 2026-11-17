//lagrange interpolation
#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
using namespace std;
double Lagrange(const vector<double> &v1,const vector<double> &v2,double num)
{
    int n = v1.size();
    double lterm,result=0;
    for (int i = 0; i < n; i++)
    {
        lterm=1;
        for(int j=0;j<n;j++)
        {
            if(j==i) continue;
            double denom = v1[i]-v1[j];
            if(fabs(denom)<1e-12) return NAN;
            lterm *= (num-v1[j])/(denom);
        }
        result += v2[i]*lterm;
    }
    return result;
}
int main()
{
    vector<double> xi;
    vector<double> fxi;
    int n;
    cout<<"Enter the number of data points : ";
    cin>>n;
    for(int i=0;i<n;i++)
    {
        int data;
        cout<<"Enter x"<<i<<" : ";
        cin>>data;
        xi.push_back(data);
        cout<<"Enter y"<<i<<" : ";
        cin>>data;
        fxi.push_back(data);  
    }
    double num;
    cout<<"Enter the number for which function value is to be interpolated : ";
    cin>>num;
    double ans = Lagrange(xi,fxi,num);
    if(isnan(ans))
    {
        cout<<"Zero division Error!"<<endl;
        return -1;
    }
    cout<<"The value of f("<<num<<") = "<<setprecision(2)<<ans<<endl;
    return 0;
}