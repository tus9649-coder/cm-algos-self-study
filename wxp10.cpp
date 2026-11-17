//wap to solve system of n varibales equation using gauss jordan method.
#include <iostream>
#include <vector>
using namespace std;
vector<double> scale(double num,vector<double> vec)
{
    for(auto &it: vec)
    {
        it*=num;
    }
    return vec;
}
vector<double>& scale_to(double num,vector<double>& vec)
{
    for(auto &it: vec)
    {
        it*=num;
    }
    return vec;
}
void subtract(vector<double> &vec1,vector<double> vec2){
    int i=0;
    for(auto &it: vec1){
        it -= vec2[i++];
    }
}
int main()
{
    int n;
    cout<<"Enter the value of n : ";
    cin>>n;
    vector<vector<double>> vec(n,vector<double>(n));
    cout<<"Enter vector A : "<<endl;
    for(auto &it : vec)
    {
        for(auto &i : it)
        {
            cin>>i;
        }
    }
    vector<double> bvec(n);
    cout<<"Enter B vector : "<<endl;
    for(auto &it : bvec){
        cin>>it;
    }
    for(int i = 0; i < n; i++)  //new column of B vec
    {
    vec[i].push_back(bvec[i]);
    }
    //apply gauss jordan
    for (size_t j = 0; j < n; j++)
    {
        for(size_t i=0;i<n;i++)
        {
            if(j==i) continue;
            subtract(scale_to(vec[j][j],vec[i]),scale(vec[i][j],vec[j]));
        }
    }
    //write solutions
    cout<<"sotuion are : ";
    for (size_t i = 0; i < n; i++)
    {
        cout<<vec[i][n]/vec[i][i]<<" ";
    }
    return 0;
}