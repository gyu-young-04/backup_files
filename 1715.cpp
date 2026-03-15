#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int main(){
    int N;
    cin>>N;
    int num;
    priority_queue<int,vector<int>,greater<int>> pq;    // 작은값이 우선순위가 높다
    for(int i=0;i<N;i++){
        cin>>num;
        pq.push(num);
    }
    int sum=0;
    int n1,n2;
    for(int i=0;i<N-1;i++){
        n1=pq.top();
        pq.pop();
        n2=pq.top();
        pq.pop();
        sum+=n1+n2;
        pq.push(n1+n2);
    }
    cout<<sum;
}