#include<iostream>
using namespace std;
int main(){
    int N;
    while(cin>>N){
        int r=(N+1)/2;
        int a=((r-1)*(N-1)/2+N-3);
        int ans=9+6*a;
        cout<<ans<<endl;
    }
    return 0;
}