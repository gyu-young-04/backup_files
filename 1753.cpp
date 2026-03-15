#include <iostream>
#include <vector>
#include <string>
#include <queue>
using namespace std;

// 흠..
// 최단경로이기에 bfs 사용 - 이건 먼저도착하고 그런게 아니기에 가중치의 합이 작은(최단거리) 발견시에 출력하는 우선순위큐 사용
// 정점을 여러번 방문할 필요가 없다 가장 가중치가 작은 경로를 먼저 수행했기에 가중치합의 비교만 수행하면 된다


// 항상 메모리를 할당하기 이전에 거름망이 있다면 저장할필요가 없어지므로 중요하다
// 항상 저장할 상황을 그림으로 표현하고 그걸 코드로 표현하는 습관 - 이해하기쉬움
// 중복방문,중복저장,불필요한 노드 탐색 같은것들만 없애려고 생각하다보면 코드작성이 좋아진다
int main(){

    int N,V;        // 정점과 간선을 받는다
    cin>>N>>V;
    int start;
    cin>>start;     // 시작지점
    vector<vector<pair<int, int>>> graph(N + 1);        // 정점에 이어져있는 간선의 정보를 받을때
    vector<int> min(N+1,1e9);        // 최단거리(가중치합 계산한 결과,일단 가장큰값 저장)      
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq;          // (가중치,현재있는정점) 저장하기위해 pair 사용 
    min[start]=0;                 // 시작지점은 0으로 설정
                               
    for(int i=0;i<V;i++){   // 총 V번 간선의 설명을 받는다
        int a,b,c;
        cin>>a>>b>>c;
        graph[a].push_back({b,c});     // 
        
    }
    pair<int,int> p;
    pq.push({0,start});
    // pq 에는 (2,2) (3,3) 저장되어있음
    while(!pq.empty()){  // string 뒤에 그 과정의 가중치의 합을 저장해두자
        p=pq.top();       // p={2,2}
        pq.pop();
        if(min[p.second]<p.first)      // 더 나은 경로가 아니라면 - 빠르게 처리할 필요 없는 것들 무시
            continue;   
        for(int i=0;i<graph[p.second].size();i++){
            int weight,next;
            next=graph[p.second][i].first;
            weight=p.first+graph[p.second][i].second;
            if(min[next] > weight){     // 더 나은 경로가 맞다면 - 
                min[next]=weight;
                pq.push({weight,next});
            }
        }
    }
    for(int i=1;i<N+1;i++){
        if(min[i]!=1e9)
            cout<<min[i]<<"\n";
        else    
            cout<<"INF"<<"\n";
    }



}