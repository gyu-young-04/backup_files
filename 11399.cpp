#include <iostream>
#include <vector>
#include <queue>
using namespace std;


int main(){
    int N;
    cin>>N;
    // 정렬을 그냥 해버릴까?    - 자동정렬되는 pq 이용하면 되겠다
    priority_queue<int> pq;
    int time;
    for(int i=0;i<N;i++){
        cin>>time;
        pq.push(time);
    }
    int sum=0;
    for(int i=1;i<N+1;i++){
        sum+=pq.top()*i;
        pq.pop();
    }
    cout<<sum;

}