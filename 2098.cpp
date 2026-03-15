#include <iostream>
#include <vector>
using namespace std;

// 시작 도시에서 나가서 다시 시작도시로 들어와야함


// 시작도시를 그냥 1로 두고 방문표시를 비트마스킹으로 한다
// dfs를 이용한다  
// 방문 상태가 같고 현재 도시가 같다면 이전에 계산해둔 값을 가져와 쓴다
// (방문상태,현재위치) 2차원 배열로 저장하기
// 2의 17승 , 17 의 저장공간 필요

int sums[1<<16][17];        // 방문상태와 현재위치에서 나머지도시들을 도는데 드는 최소비용 저장
int m=2e9;

int dfs(int N,int now,int visit,const vector<vector<int>>& cost){      // 현재위치,방문상태를 입력받고
    if(sums[visit][now]!=-1){        // 이전에 계산했으면
        return sums[visit][now];
    }
    if(visit==(1<<N)-1){            // 모든 곳 방문
        if (cost[now][1] != 0) return cost[now][1];
        return 1e9; // 갈 수 없는 경우 아주 큰 값 반환 - 갈수없었음을 표현
    }
    sums[visit][now] = 1e9;
    for(int i=1;i<N+1;i++){
        if(cost[now][i]!=0){
            if((visit&(1<<(i-1)))==0){
                int res = dfs(N, i, visit | (1 << (i - 1)), cost);     
                if(res!=1e9){    // 다음도시로 갔을때 최소비용을 구해서 그 값이 존재한다면(갈수있었다면)
                    sums[visit][now] = min(sums[visit][now], res + cost[now][i]);           // 이전에 구해놨던 최솟값과 현재루트에서의 최솟값중 더 작은값을 채택
                }
            }
        }
    }
    return sums[visit][now];        
}



int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    for (int i = 0; i < (1 << 16); i++) {
        for (int j = 0; j < 17; j++) {
        sums[i][j] = -1; // 또는 2e9
        }
    }
    int N;
    cin>>N;
    vector<vector<int>> cost(N+1,vector<int>(N+1,0));
    for(int i=1;i<N+1;i++){
        for(int j=1;j<N+1;j++){
            cin>>cost[i][j];
        }
    }
    int visit=1;    // 2번 방문시 visit+=1<<1;
    cout<<dfs(N,1,1,cost)<<"\n";
}