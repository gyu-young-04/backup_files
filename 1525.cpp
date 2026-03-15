#include <iostream>
#include <vector>
#include <deque>
#include <string>
#include <unordered_map>
using namespace std;

// 정렬된 key 순회가 필요할때 map을 쓰면 좋지만 지금처럼 그냥 방문했다는 사실만을 기록하기 위해서는 unordered_map이 더 빠르다
// string 사용시 간단해진다 이차원 벡터로 정답과 비교할때는 많은 시간이 걸린다
class Node{
    public:
        int depth;
        int blank;
        vector<vector<int>> v;
        Node(int d,vector<vector<int>> vec){
            depth=d;
            v=vec;
        }
    };

string toString(const vector<vector<int>>& v){
    string s = "";
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            s += char(v[i][j] + '0');
        }
    }
    return s;
}

int main(){
    int zero;
    vector<vector<int>> v(3,vector<int> (3,0)); // 3,3 2차원 행렬 설정
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            cin>>v[i][j];
            if(v[i][j]==0)
                zero=i*3+j;

        }
    }               // v에 저장 - 초기상태
    deque<Node> dq;          // 2차원 배열 저장하는 덱 정의
    unordered_map<string,bool> mp;
    Node a(0,v);
    a.blank=zero;
    int n=-1;
    dq.push_front(a);
    while(!dq.empty()){
        // 0을 오른쪽으로 갈수있는 위치
        a=dq.front();
        string s=toString(a.v);
        mp[s]=true;
        int i=(a.blank)/3,j=(a.blank)%3,tmp;       
        dq.pop_front();
        if(s=="123456780"){
           n=a.depth;
           break;
        }
        if((a.blank)%3!=2){
            Node b(a.depth+1,a.v);
            tmp=b.v[i][j+1];
            b.v[i][j+1]=0;
            b.v[i][j]=tmp;
            b.blank=a.blank+1;
            s=toString(b.v);
            if(!mp[s]){        // 방문한 적이 없다면
                dq.push_back(b);
                 mp[s]=true;
            }
        }
        // 왼쪽으로 갈수있는 위치
        if((a.blank)%3!=0){
            Node b(a.depth+1,a.v);
            tmp=b.v[i][j-1];
            b.v[i][j-1]=0;
            b.v[i][j]=tmp;
            b.blank=a.blank-1;
            s=toString(b.v);
            if(!mp[s]){        // 방문한 적이 없다면
                dq.push_back(b);
                 mp[s]=true;
            }
        }
        // 아래쪽으로 갈수있는 위치
        if((a.blank)/3!=2){
            Node b(a.depth+1,a.v);
            tmp=b.v[i+1][j];
            b.v[i+1][j]=0;
            b.v[i][j]=tmp;
            b.blank=a.blank+3;
            s=toString(b.v);
            if(!mp[s]){        // 방문한 적이 없다면
                dq.push_back(b);
                 mp[s]=true;
            }
        }
        // 위쪽으로 갈수있는 위치
        if((a.blank)/3!=0){
            Node b(a.depth+1,a.v);
            tmp=b.v[i-1][j];
            b.v[i-1][j]=0;
            b.v[i][j]=tmp;
            b.blank=a.blank-3;
            s=toString(b.v);
            if(!mp[s]){        // 방문한 적이 없다면
                dq.push_back(b);
                 mp[s]=true;
            }
        }

    }
    cout<<n;
}