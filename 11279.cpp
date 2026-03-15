#include <iostream>
#include <string>
#include <queue>
using namespace std;

// 0을 입력받으면 최대값출력하고 그 수 배열에서 제외 (입력받을때 정렬할까? 중복된 데이터가 없으면 set 사용하면 되긴하는데 중복 허용이겠지?)
// 그 외 자연수 x 를 입력받으면 그 수 배열에 첨가 - 이때 정렬한다면 시간복잡도가 커질텐데..
// 우선순위 큐 - 내부적으로 max heap 자료구조 사용됨 (기본적으로 큰 값을 우선순위가 높다고 판단)

// 중복을 허용하지 않는,정렬된 - set
// 정렬된, 최대값 혹은 최솟값,최단거리 , 최소비용 - priority_queue
// 인덱스적인 접근 - vector
// 들어온 순서대로 , 최선의 방법,가장 가까운곳부터 탐색 - queue,deque
// 모든 경우의 수 - dfs - 재귀
// 쌍의 구조,정렬된 - map


int main(){
    int N;
    cin>>N;
    priority_queue<int> pq;     // 기본값으로 큰 값을 우선순위가 높다고 판단
    vector<int> v;
    for(int i=0;i<N;i++){
        int k;
        cin>>k;
        if(k==0){
            if(pq.empty())
                v.push_back(0);
            else {
                v.push_back(pq.top());
                pq.pop();
            }
        }
        else if(k>0){
            pq.push(k);
        }
    }
    for(int i=0;i<v.size();i++){
        cout<<v[i]<<"\n";
    }
}