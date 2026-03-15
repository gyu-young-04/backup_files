#include <iostream>
#include <vector>
#include <queue>
using namespace std;

void sorting(vector<int>& v){     // 정답을 저장하여 리턴
    int size;
    cin>>size;
    int middle;
    cin>>middle;
    v.push_back((size+1)/2);
    priority_queue<int> pq2;        // 중앙값 보다 크면 pq1에 추가
    priority_queue<int,vector<int>,greater<int>> pq1;   // 가장 작은값
    //pq1 23 24 41                           // 중앙값 보다 작으면 pq2에 추가
    //pq2 -31 -3 13 22              // size가 짝수인것에서 값 도출
    pq1.push(middle);
    v.push_back(middle);
    for(int i=0;i<(size-1)/2;i++){       
        int num1,num2;
        cin>>num1>>num2;
        int minn=min(num1,num2);
        int maxx=max(num1,num2);
        
        if(middle<=minn&&middle<=maxx){
            pq1.pop();
            pq2.push(middle);
            pq1.push(minn);
            pq1.push(maxx);
        }
        else if(middle>=minn&&middle>=maxx){
            if(pq2.empty()){
                pq2.push(minn);
                pq1.push(maxx);
                middle=pq1.top();
                v.push_back(middle);
                continue;
            }
            else if(pq2.top()<=maxx){
                pq1.push(maxx);
                pq2.push(minn);
            }
            else{
                pq1.push(pq2.top());
                pq2.pop();
                pq2.push(minn);
                pq2.push(maxx);
            }
        }
        else if(middle>=minn&&middle<=maxx){
            pq2.push(minn);
            pq1.push(maxx);
        }
        middle=pq1.top();
        v.push_back(middle);
    }

}

int main(){
    int N;
    cin>>N;     // 시행횟수
    
    vector<int> answer;
    for(int i=0;i<N;i++){
        sorting(answer);
    }
    
    int now=0;      // 현재지점
    int start=0;    // 시작지점
    for(int i=0;i<N;i++){
        int n=answer[now];
        cout<<answer[now]<<"\n";
        now++;
        start=now;
        for(int j=0;j<n;j++){
                        // 1 1
            if((now-start)%10==0&&now!=start){
                cout<<"\n";
            }
            cout<<answer[now]<<" ";
            now++;
        }
        cout<<"\n";
    }


}