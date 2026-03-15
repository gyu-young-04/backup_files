#include <iostream>
#include <vector>
#include <utility>
#include <queue>
using namespace std;



int route(int now,vector<vector<pair<int,int>>>& map,int goal){       // 현재위치에서 목표위치까지의 가중치의 합 최소
    pair<int,int> p;    // (가중치의 합,현재위치)
    priority_queue<pair<int,int>,vector<pair<int,int>>, greater<pair<int,int>>> pq;
    vector<int> dist(map.size(), 2e9);  // 중복해서 거쳐가게 된다면 가중치의 합이 작은걸 채택하기 위함 - 더 큰 가중치의 값이라면 굳이 할필요 없음
    pq.push({0,now});
    while(!pq.empty()){
        p=pq.top();
        if(p.second==goal)
            return p.first;
        if(dist[p.second]<p.first){
            pq.pop();
            continue;
        }
        int a,b;
        for(int i=0;i<map[p.second].size();i++){
            a=map[p.second][i].first;       // 현재위치
            b=p.first+map[p.second][i].second;  // 가중치의 합
            if(b < dist[a]){    // 더 짧은 경로 발견 시
                dist[a] = b;
                pq.push({b, a});
            }
        }
        pq.pop();
    }
    return -1;
}

int main(){
    int N,E;
    cin>>N>>E;          // 정점, 간선의 수를 받기
    int a,b,c;
    vector<vector<pair<int,int>>> map(N+1);
    for(int i=0;i<E;i++){
        cin>>a>>b>>c;
        map[a].push_back({b,c});
        map[b].push_back({a,c});
    }
    int v1,v2;          // 두가지 방식의 길이 존재할것
    cin>>v1>>v2;        // 1 -> v1 -> v2 -> N
                        // 1 -> v2 -> v1 -> N
                        // 현재상태 표시방법 - 가중치의 합 , 현재 위치 (총 두가지 이기에 pair 사용?)
    int sum1=0,sum2=0;
    int r1=route(1,map,v1);
    int r2=route(v1,map,v2);
    int r3=route(v2,map,N);
    if(r1==-1||r2==-1||r3==-1){
        sum1=-1;
    }
    else sum1=r1+r2+r3;

    int R1=route(1,map,v2);
    int R2=route(v2,map,v1);
    int R3=route(v1,map,N);
    if(R1==-1||R2==-1||R3==-1){
        sum2=-1;
    }
    else sum2=R1+R2+R3;
    cout<<min(sum1,sum2);
}