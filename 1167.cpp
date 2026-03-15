#include <iostream>
#include <vector>
#include <tuple>
#include <set>
#include <map>
using namespace std;

// 간선 추가 - 간선 양옆 정점들의 관계 변경

// 전부 추가되고 나서 계산하는법 ?

// 간선이 추가됨에 따라 최대값을 이용하는 방법은 완전히 루트가 달라질수있기에
// 비효율적이며 따라서 간선이 모두 추가된 상태에서 접근해야한다

// 어떠케 최대값을 찾을수 있을까 효율적으로

// 간선의 길이중 가장 긴것부터?

// 트리는 모든 정점이 연결되어있고 순환하지 않게 만들어진 그래프라는 사실..

// 어떤 정점에서 다른 정점으로 가는 루트는 한가지밖에 없다
// 어떤 한 정점을 정해서 그 곳에서 다른 정점으로 향하는 루트중 가장 긴 길이의 정점이 
// 루트의 지름의 양끝단이 된다

// 간선이 추가될때마다 1로부터 차례대로 다른 정점까지 가는 길이를 측정
// 가장 긴 정점을 추출 후 그 점으로 부터 BFS수행

int max1=0;
int max2;

void tree(int i,int sum,const vector<vector<pair<int, int>>>& route,vector<bool>& visit){ 
    // 시작지점 ,현재까지 길이, 간선정보, 방문 여부, 길이 저장
    visit[i]=true;  // 방문함
    if(max1<sum){
        max1=sum;
        max2=i;
    }
    for(auto it=route[i].begin();it!=route[i].end();it++){
        int a,c;        // a는 길이
        a=it->second;
        c=it->first;
        if(visit[c]==false){//방문한적 없음
                tree(c,sum+a,route,visit);
        }
    }
}

// vector로 정점에 연결되어있는 간선정보를 저장하자


int main(){
    int N,a;
    cin>>N;
    // 처음 입력받은 간선의 한 정점에서 다른 모든 정점들로 가는 길이를 저장
    // 간선정보 - (정점번호,길이)
    vector<vector<pair<int, int>>> route(N + 1);
    for(int i=0;i<N;i++){
        cin>>a;     // 정점 번호
        int b,length;   // 연결된 정점 번호, 간선길이
        // i=0 일때 받은 첫 정점번호인 a가 시작점
        while(true){
            cin>>b;
            if(b==-1)
                break;
            cin>>length;
            route[a].push_back({b,length});
        }
    }
    vector<bool> visit(N+1); // 방문했는가 저장
    visit.assign(N+1,false);
    int sum=0;
    tree(1,0,route,visit);
    visit.assign(N+1,false);
    max1=0;
    tree(max2,0,route,visit);   // 노드로부터 가장 먼 루트 길이 찾기
    cout<<max1<<"\n";
}