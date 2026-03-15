#include <iostream>
#include <string>
#include <stack>
#include <vector>
using namespace std;


stack<int> span1(vector<int> &v,int size){
    stack<int> s;
    for(int i=0;i<size;i++){
        int span = 1;
        for(int j=i-1;j>=0;j--){
            if(v[i]<v[j]){
                break;
            }
            else {
                span++;
            }


        }
        s.push(span);
    }
    return s;
    

}

int main(){
    vector<int> v={6,4,5,2,8,1};
    stack<int> s(span1(v,6));
    while(!s.empty()){
        cout<<s.top()<<" ";
        s.pop();
    }

}