#include <iostream>
#include <vector>
#include <set>
#include <tuple>
using namespace std;

// 모든 다리 조사
// 다리길이 작은순으로 정렬
// 연결
// 만약 두 섬이 이미 연결이 되어있다면 연결 X
// 다리정보 저장(길이,가로,시작지점)

void change(int i,int j,int area_num,vector<vector<int>>& area,vector<vector<bool>>& visit){
    int dx[4]={0,0,-1,1};
    int dy[4]={1,-1,0,0};
    int N=area.size(),M=area[0].size();
    if(visit[i][j]==true)
        return;
    visit[i][j]=true;
    if(area[i][j]==0)
        return;
    area[i][j] = area_num;
    for(int k=0;k<4;k++){
        int nx=i+dx[k],ny=j+dy[k];
        if(nx>=0&&nx<N&&ny>=0&&ny<M){
            change(nx,ny,area_num,area,visit);
        }
    }
}
set<tuple<int,int,int>> bridges;    //  두 섬들의 번호와 길이 

void bridge(int x,int y,vector<vector<int>>& area){       // 이지점으로 동서남북 다리 존재 확인
    int N=area.size(),M=area[0].size();
    if(x>0&&area[x-1][y]==0){   // 위로 가능
        for(int i=x-1;i>=0;i++){
            if(area[i][y]!=0){      // 새로운 섬을 발견
                if(area[x][y]!=area[i][y]){
                    if(x-i-1>1)
                        bridges.insert({x-i-1,area[x][y],area[i][y]});
                }
                break;
            }
        }
    }
    if(x<N-1&&area[x+1][y]==0){   // 아래로 가능
        for(int i=x+1;i<N;i++){
            if(area[i][y]!=0){      // 새로운 섬을 발견
                if(area[x][y]!=area[i][y]){
                    if(i-x-1>1)
                        bridges.insert({i-x-1,area[x][y],area[i][y]});
                }
                break;
            }
        }
    }
    if(y>0&&area[x][y-1]==0){   // 왼으로 가능
        for(int i=y-1;i>=0;i++){
            if(area[x][i]!=0){      // 새로운 섬을 발견
                if(area[x][y]!=area[x][i]){
                    if(y-i-1>1)
                        bridges.insert({y-i-1,area[x][y],area[x][i]});
                }
                break;
            }
        }
    } 
    if(y<M-1&&area[x][y+1]==0){   // 오른으로 가능
        for(int i=y+1;i<M;i++){
            if(area[x][i]!=0){      // 새로운 섬을 발견
                if(area[x][y]!=area[x][i]){
                    if(i-y-1>1)
                        bridges.insert({i-y-1,area[x][y],area[x][i]});
                }
                break;
            }
        }
    }       
}

int find(int num,int parent[]){     //num의 부모를 찾아서 리턴
    if(num==parent[num])
        return num;
    else return find(parent[num],parent);
}

int main(){
    int N,M;
    cin>>N>>M;
    vector<vector<int>> area(N,vector<int>(M,0));
    vector<vector<bool>> visit(N,vector<bool>(M,false));
    for(int i=0;i<N;i++){
        for(int j=0;j<M;j++){
            cin>>area[i][j];
        }
    }
    int area_num=1;
    for(int i=0;i<N;i++){
        for(int j=0;j<M;j++){
            if(area[i][j]==1&&visit[i][j]==false){
                change(i,j,area_num,area,visit);
                area_num++;
            }
        }
    }

    for(int i=0;i<N;i++){
        for(int j=0;j<M;j++){
            if(area[i][j]!=0)
                bridge(i,j,area);
        }
    }
    // 섬번호를 1,2,3,4... 붙인다

    // 각 섬을 연결하는 최소길이의 다리들을 찾는 방법?

    // 각 섬의 위치정보를 따로 모아서 저장

    // 길이가 작은 것들이 앞에 와있음

    int sum=0;
    int bridge_num=0;
    int parent[7];
    for(int i=1;i<area_num;i++){
        parent[i]=i;
    }

    for(auto it=bridges.begin();it!=bridges.end();it++){
        int length,num1,num2;
        tie(length,num1,num2)=*it;
        if(find(num1,parent)!=find(num2,parent)){     // 부모가 다르다면
            sum+=length;
            bridge_num++;
            parent[find(num1,parent)]=find(num2,parent);
        }
        
    }
    if(bridge_num+2==area_num){
        cout<<sum<<"\n";
    }
    else cout<<"-1"<<"\n";

}