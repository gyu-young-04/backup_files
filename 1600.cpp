#include <iostream>
#include <vector>
#include <queue>
#include <tuple>
using namespace std;

// 진행도중 저장해야할것: 현재 위치, 남은 말 횟수, 동작횟수
// bfs를 이용할때 고려할것 - 표의 가장자리 인덱스 오버 문제, 방문 했는지 문제

int main(){
    // queue 를 이용해서 순차적으로 삽입

    // (0,0) k 0

    // (1,0) k 1  (0,1) k 1 

    // tuple로 정보 저장
    // 방문기록할때 2차원배열에다가 k의 횟수도 추가해야함
    // k의 횟수가 다르면 다른 동작으로 간주하기위함
    tuple<int,int,int,int> tp;
    queue<tuple<int,int,int,int>> q;

    // 현재 x좌표, 현재 y좌표 , 남은 k 횟수 , 동작 횟수

    int k,W,H;
    cin>>k;
    cin>>W>>H;
    int a;
    vector<vector<int>> v(H,vector<int>(W,0));
    for(int i=0;i<H;i++){
        for(int j=0;j<W;j++){
            cin>>a;
            v[i][j]=a;
        }
    }
    vector<vector<vector<bool>>> visit(H,vector<vector<bool>>(W,vector<bool>(k+1,false)));
    // false - 방문한적 없음
    tp={0,0,k,0};
    q.push(tp);
    while(!q.empty()){
        tp=q.front();
        q.pop();
        int x,y,remain_k,dist;
        tie(x,y,remain_k,dist)=tp;  // 일반적인 방식
        if(x==H-1&& y==W-1){
            cout<<dist<<"\n";
            return 0;
        }
        int dx[] = {1, -1, 0, 0};
        int dy[] = {0, 0, 1, -1};
        for (int i = 0; i < 4; i++) {
            int nx = x + dx[i], ny = y + dy[i];
        // 맵 범위 내에 있고, 벽이 아니며, 이 'remain_k' 상태로 방문한 적 없을 때
        if (nx >= 0 && nx < H && ny >= 0 && ny < W) {
            if (v[nx][ny] == 0 && !visit[nx][ny][remain_k]) {
                visit[nx][ny][remain_k] = true; // 큐에 넣기 전에 체크!
                q.push({nx, ny, remain_k, dist + 1});
                }
            }
        }
        if(remain_k>0){
            int dx[] = {2, 2, 1, 1,-2,-2,-1,-1};
            int dy[] = {-1, 1, 2, -2,-1,1,-2,2};
            for (int i = 0; i < 8; i++) {
            int nx = x + dx[i], ny = y + dy[i];
        // 맵 범위 내에 있고, 벽이 아니며, 이 'remain_k' 상태로 방문한 적 없을 때
                if (nx >= 0 && nx < H && ny >= 0 && ny < W) {
                    if (v[nx][ny] == 0 && !visit[nx][ny][remain_k-1]) {
                        visit[nx][ny][remain_k-1] = true; // 큐에 넣기 전에 체크!
                        q.push({nx, ny, remain_k-1, dist + 1});
                    }
                }
            }
        }
    }
    cout<<"-1"<<"\n";
    return 0;
}