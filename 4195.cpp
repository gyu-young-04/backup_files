#include <iostream>
#include <vector>
#include <unordered_map>        // 이름을 숫자로 표시하기위함
#include <string>
using namespace std;

// 정렬이 필요없고 그룹을 정의할수 있는 저장방법 - set?
// 흠.. 실제 네트워크를 표현하면 시간복잡도가 커진다?
// 항상 문제에서 필요로하는 구조를 꼭 제작할 필요는 없다
// 표현만 가능하다면 간단한 구조가 메모리와 시간복잡도가 적기에 좋다

int find(int s,vector<int>& root){      // s는 학생번호
    if(root[s]==s)
        return s;
    else 
        return find(root[s],root);
}


int plus1(vector<int>& root,int s1,int s2,vector<int>& n){        // s1 s2 의 친구네트워크의 합을 리턴한다
    int a,b;
    a=find(s1,root);     // find 함수 - 문자열의 루트를 찾아내는
    b=find(s2,root);
    if(a!=b){           // 친구관계가 다른 네트워크라면
        root[b]=a;
        n[a]+=n[b];     // 친구 연결
    }
    return n[a];

}


void network(vector<int>& v){
    int n;
    cin>>n;
    string s1,s2;
    int number=0;
    unordered_map<string,int> up;
    vector<int> root(2*n,0);            // 일단 크기는 2*n개가 필요     친구관계를 수평적인 관계가 아닌 기준 친구가 있다고 표현하는게 간단해짐
    vector<int> num(2*n,0);             // 친구 숫자 세기
    for(int i=0;i<n;i++){
        cin>>s1>>s2;
        if(up.find(s1)==up.end()){      // 사람이 없었다면 맵에 추가해준다
            up[s1]=number;
            root[number]=number;        // 처음 생긴 친구이기에 일단 자신의 번호를 자신으로 - 루트설정
            num[number]=1;              // 자기자신만이 친구
            number++;
        }
        if(up.find(s2)==up.end()){
            up[s2]=number;
            root[number]=number;
            num[number]=1;
            number++;
        }
        v.push_back(plus1(root,up[s1],up[s2],num));
    }
}


int main(){
    int N;
    cin>>N;
    vector<int> v;
    for(int i=0;i<N;i++){
        network(v);             // v에 2 3 4 첨가하는 함수
    }
    for(int i=0;i<v.size();i++){
        cout<<v[i]<<"\n";
    }
}