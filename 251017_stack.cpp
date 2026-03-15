#include <iostream>
#include <stack>
#include <vector>
using namespace std;



void span(vector<int>& X,int n){     // x=  6 3 4 5 2
    stack<int> s;
    s.push(1);                  // 처음 6에대한 값  1
    for(int i=0;i<n-1;i++){
        if(X[i]<=X[i+1]){
            s.push(s.top()+1);
            continue;
        }
        else{
            s.push(1);
            continue;
        }

    }
    while(!s.empty()){
        cout<<s.top()<<" ";
        s.pop();
    }

}

int main(){
    vector<int> v={6,3,4,5,2};      // 1 1 2 3 1 거꾸로 출력
    span(v,v.size());

}