#include <iostream>
#include <vector>
#include <cmath>
using namespace std;



int main(){
    int N,D,p;
    cin>>N>>D>>p;
    int sum=0,now=0;
    vector<int> v(N,0);
    for(int i=0;i<N;i++){
        cin>>v[i];
    }
    while(true){
        if(now>=N)
            break;
        if(v[now]-D>0){
            v[now]-=D;
            sum++;
            continue;
        }
        else if(v[now]-D==0){
            sum++;
            now++;
            continue;
        }
        else{
            int a;
            sum++;
            if(now>=N-1)
                break;
            now++;
            a=floor((D-v[now-1])*p/100);
            if(a>=v[now]){
                now++;
                continue;
            }
            else {
                v[now]-=a;
            }
        }
    }
    cout<<sum<<"\n";
}