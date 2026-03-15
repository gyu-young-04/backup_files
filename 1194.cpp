#include <iostream>
#include <vector>
#include <string>
#include <tuple>
#include <queue>
using namespace std;

// 현재위치 , 열쇠 가진거 여부 , 이동횟수
bool visit[51][51][256];

int main(){
    int N,M;
    cin>>N>>M;
    int sx,sy;
    vector<vector<char>> v(N,vector<char>(M,' '));
    for(int i=0;i<N;i++){
        for(int j=0;j<M;j++){
            cin>>v[i][j];
            if(v[i][j]=='0'){   //string 은 ""
                sx=i,sy=j;
                v[i][j]='.';
            }
        }
    }
    int key=0;    // 000000    비트연산을 이용하면 간단
    tuple<int,int,int,int> tp={sx,sy,key,0};
    queue<tuple<int,int,int,int>> q;
    q.push(tp);
    visit[sx][sy][key]=true;
    while(!q.empty()){
        tp=q.front();
        q.pop();
        int x,y,dist;
        tie(x,y,key,dist)=tp;
        if(v[x][y]=='1'){
            cout<<dist<<"\n";
            return 0;
        }
        if(v[x][y]<'g'&&v[x][y]>='a'){
            int a=v[x][y]-'a';  // a=0 b=1 c=2..
            key=(key|(1<<a));      // 키의 존재를 확인
            
        }
        if(v[x][y]<'G'&&v[x][y]>='A'){
            int a=v[x][y]-'A';  // A=0 B=1 C=2..
            if(((1<<a)&key)==0){       // key가 없다
               continue;
            }       
        }

        // 비트연산에서는 연산순서가 복잡해지기에 
        // 괄호 적극적인 활용

        int dx[4]={0,0,-1,1};
        int dy[4]={-1,1,0,0};
        for(int i=0;i<4;i++){
            int nx=x+dx[i],ny=y+dy[i];
            if(nx>=0&&nx<N&&ny>=0&&ny<M&&visit[nx][ny][key]==false&&v[nx][ny]!='#'){       // 갈수있다면
                visit[nx][ny][key]=true;
                q.push({nx,ny,key,dist+1});
            }
        }

    }
    cout<<"-1"<<"\n";
    return 0;
}