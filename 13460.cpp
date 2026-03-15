#include <iostream>
#include <vector>
#include <queue>
using namespace std;

// 빨간구슬 구멍으로 파란구슬 구멍으로 가면 안됨
// 중력으로 구슬 이동시킬수있다
// 상하좌우
// 공 동시에 움직임     동시에 구슬 2개 빠져도 실패

// 최소 몇번 이라는 키워드 - BFS

// .은 빈칸  #은 벽     o는 구멍의 위치     R - 빨간구슬  B - 파란구슬

// R과 B의 위치가 계속 변동할것임 나머지 변하지 않는것들은 그대로 둘것

// R과 B의 위치만 pair로 저장하면서 수행하면 될것같음

bool visit[10][10][10][10];     //false로 초기화 되어있음

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int N,M;
    cin>>N>>M;
    char a;
    pair<int,int> answer;
    vector<vector<bool>> map(N,vector<bool>(M,false));
    int storage=0;     // 현재상황 저장   (12580) - (red [1][2]  blue[5][8] 시행횟수 0)
    for(int i=0;i<N;i++){
        for(int j=0;j<M;j++){
            cin>>a;
            if(a!='#'){
                map[i][j]=true;
                if(a=='R'){
                storage+=10000*i;
                storage+=1000*j;
                }
                if(a=='B'){
                storage+=100*i;
                storage+=10*j;
                }
                if(a=='O'){
                answer={i,j};
                }
            }
        }
    }     
    queue<int> que;
    que.push(storage);  
    while(!que.empty()){
        int now=que.front();
        que.pop();
        // 함수를 정의?
        int red_x=now/10000;
        int red_y=(now / 1000) % 10;
        int blue_x=(now / 100) % 10;
        int blue_y=(now / 10) % 10;
        visit[red_x][red_y][blue_x][blue_y]=true;
        // 왼쪽으로 기울이기
        bool move_red=true,move_blue=true;      // 움직일수있음
        int red_x_new=red_x;
        int red_y_new=red_y;
        int blue_x_new=blue_x;
        int blue_y_new=blue_y;
        for(int i=red_y-1,j=blue_y-1;i>=0,j>=0;i--,j--){
            int who=2;
            if(blue_x_new==answer.first&&blue_y_new==answer.second){
                move_blue=false;
            }
                
            if(red_x_new==answer.first&&red_y_new==answer.second){
                move_red=false;
            }
            if(map[red_x_new][i]==false){       // 벽에 부딪힘
                if(move_red==true){
                    move_red==false;
                    red_y_new=i+1;
                    who=0;
                }
            }
            if(map[blue_x_new][j]==false){      // 벽에 부딪힘
                if(move_blue==true){
                    move_blue==false;
                    blue_y_new=j+1;
                    who=1;
                }
            }
            if(red_x_new==blue_x_new&&i==j){
                if(red_x_new==answer.first&&i==answer.second)
                    break;
                // who가 0 이라면 blue의 위치를 변경
                if(who==0){
                    blue_y_new=j+1;
                    move_blue=false;
                }
                else if (who==1){
                    red_y_new=i+1;
                    move_red=false;
                }
            }
            if(move_red==false&&move_blue==false){  // 위치 고정됨
                if(blue_x_new==answer.first&&blue_y_new==answer.second){
                    break;
                }
                if(red_x_new==answer.first&&red_y_new==answer.second){
                    cout<<now%10<<"\n";
                    return 0;
                }
            }
        }
        int left=10000*red_x_new+1000*red_y_new+100*blue_x_new+10*blue_y_new+1;
                if(left%10==0){      // 10번해도 불가능
                    cout<<"-1"<<"\n";
                    return 0;
                }
                if(visit[red_x][red_y][blue_x][blue_y]==false){
                   que.push(left); 
                }
        // 오른쪽으로 기울이기
        move_red=true,move_blue=true;      // 움직일수있음
        red_x_new=red_x;
        red_y_new=red_y;
        blue_x_new=blue_x;
        blue_y_new=blue_y;
        for(int i=red_y+1,j=blue_y+1;i<M,j<M;i++,j++){
            int who=2;
            if(blue_x_new==answer.first&&blue_y_new==answer.second){
                move_blue=false;
            }
                
            if(red_x_new==answer.first&&red_y_new==answer.second){
                move_red=false;
            }
            if(map[red_x_new][i]==false){       // 벽에 부딪힘
                if(move_red==true){
                    move_red==false;
                    red_y_new=i-1;
                    who=0;
                }
            }
            if(map[blue_x_new][j]==false){      // 벽에 부딪힘
                if(move_blue==true){
                    move_blue==false;
                    blue_y_new=j-1;
                    who=1;
                }
            }
            if(red_x_new==blue_x_new&&i==j){
                // who가 0 이라면 blue의 위치를 변경
                if(red_x_new==answer.first&&i==answer.second)
                    break;
                if(who==0){
                    blue_y_new=j-1;
                    move_blue=false;
                }
                else if (who==1) {
                    red_y_new=i-1;
                    move_red=false;
                }
            }
            if(move_red==false&&move_blue==false){  // 위치 고정됨
                if(blue_x_new==answer.first&&blue_y_new==answer.second){
                    break;
                }
                if(red_x_new==answer.first&&red_y_new==answer.second){
                    cout<<now%10<<"\n";
                    return 0;
                }
            }
        }
        int right=10000*red_x_new+1000*red_y_new+100*blue_x_new+10*blue_y_new+1;
                if(storage%10==0){      // 10번해도 불가능
                    cout<<"-1"<<"\n";
                    return 0;
                }
                if(visit[red_x][red_y][blue_x][blue_y]==false){
                   que.push(right); 
                } 

        // 아래쪽으로 기울이기
        move_red=true,move_blue=true;      // 움직일수있음
        red_x_new=red_x;
        red_y_new=red_y;
        blue_x_new=blue_x;
        blue_y_new=blue_y;
        for(int i=red_x-1,j=blue_x-1;i<N,j<N;i++,j++){
            int who=2;
            if(blue_x_new==answer.first&&blue_y_new==answer.second){
                move_blue=false;
            }
                
            if(red_x_new==answer.first&&red_y_new==answer.second){
                move_red=false;
            }
            if(map[i][red_y_new]==false){       // 벽에 부딪힘
                if(move_red==true){
                    move_red==false;
                    red_x_new=i-1;
                    who=0;
                }
            }
            if(map[j][blue_y_new]==false){      // 벽에 부딪힘
                if(move_blue==true){
                    move_blue==false;
                    blue_x_new=j-1;
                    who=1;
                }
            }
            if(red_x_new==blue_x_new&&i==j){
                // who가 0 이라면 blue의 위치를 변경
                if(red_x_new==answer.first&&i==answer.second)
                    break;
                if(who==0){
                    blue_x_new=j-1;
                    move_blue=false;
                }
                else if (who==1){
                    red_x_new=i-1;
                    move_red=false;
                }
            }
            if(move_red==false&&move_blue==false){  // 위치 고정됨
                if(blue_x_new==answer.first&&blue_y_new==answer.second){
                    break;
                }
                if(red_x_new==answer.first&&red_y_new==answer.second){
                    cout<<now%10<<"\n";
                    return 0;
                }
            }
        }
        int down=10000*red_x_new+1000*red_y_new+100*blue_x_new+10*blue_y_new+1;
                if(down%10==0){      // 10번해도 불가능
                    cout<<"-1"<<"\n";
                    return 0;
                }
                if(visit[red_x][red_y][blue_x][blue_y]==false){
                   que.push(down); 
                } 
        // 위쪽으로 기울이기
        move_red=true,move_blue=true;      // 움직일수있음
        red_x_new=red_x;
        red_y_new=red_y;
        blue_x_new=blue_x;
        blue_y_new=blue_y;
        for(int i=red_x-1,j=blue_x-1;i>=0,j>=0;i--,j--){
            int who=2;
            if(blue_x_new==answer.first&&blue_y_new==answer.second){
                move_blue=false;
            }
                
            if(red_x_new==answer.first&&red_y_new==answer.second){
                move_red=false;
            }
            if(map[red_x_new][i]==false){       // 벽에 부딪힘
                if(move_red==true){
                    move_red==false;
                    red_y_new=i+1;
                    who=0;
                }
            }
            if(map[blue_x_new][j]==false){      // 벽에 부딪힘
                if(move_blue==true){
                    move_blue==false;
                    blue_y_new=j+1;
                    who=1;
                }
            }
            if(red_x_new==blue_x_new&&i==j){
                // who가 0 이라면 blue의 위치를 변경
                if(red_x_new==answer.first&&i==answer.second)
                    break;
                if(who==0){
                    blue_y_new=j+1;
                    move_blue=false;
                }
                else if (who==1) {
                    red_y_new=i+1;
                    move_red=false;
                }
            }
            if(move_red==false&&move_blue==false){  // 위치 고정됨
                if(blue_x_new==answer.first&&blue_y_new==answer.second){
                    break;
                }
                if(red_x_new==answer.first&&red_y_new==answer.second){
                    cout<<now%10<<"\n";
                    return 0;
                }
                 
            }
        }
        int up=10000*red_x_new+1000*red_y_new+100*blue_x_new+10*blue_y_new+1;
                if(up%10==0){      // 10번해도 불가능
                    cout<<"-1"<<"\n";
                    return 0;
                }
                if(visit[red_x][red_y][blue_x][blue_y]==false){
                   que.push(up); 
                }

    }

}