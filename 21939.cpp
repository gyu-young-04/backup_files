#include <iostream>
#include <map>
#include <set>
#include <vector>
using namespace std;

// 난이도가 정렬되어있어야 하고 결국 같은 문제가 들어올때 중복으로 저장하면 안되니 map이 이상적으로 보인다
// 같은 난이도 존재 가능성 있음 ,, 
// map과 set을 합께 쓰는 방법으로 가자
vector<set<int>> hard(101);              // 난이도,문제의 집합 으로 표현  -- 실질적인 데이터집합
map<int,int> problem;              // 문제,난이도 으로 표현 - 데이터를 추가하기만 할것임 - 빠른 번호의 난이도 파악을 위하여
set<int> st;                                       // 난이도 만을 저장하기 위한 set - 존재성 파악
vector<int> answer;             // 정답을 저장할 곳

void add(int a,int b){          // 문제번호 난이도
    hard[b].insert(a);
    st.insert(b);
    problem[a]=b;
}

void recommend(int c){
    if(c==-1){
        int min=*hard[*st.begin()].begin();
        answer.push_back(min);
    }
    if(c==1){
        int max=*hard[*(st.rbegin())].rbegin();
        answer.push_back(max);
    }
}

void solved(int d){     // 문제번호
    int nan=problem[d];     // 난이도 체크
    hard[nan].erase(d);
    if(hard[nan].size()==0){
        st.erase(nan);
    }
}



int main(){
    int N;
    cin>>N;
    int number,e;
    string s;
    for(int i=0;i<N;i++){
        cin>>number>>e;     // 문제번호 , 난이도
        hard[e].insert(number);
        problem[number]=e;
        st.insert(e);
    }
    int M;
    cin>>M;
    for(int i=0;i<M;i++){
        cin>>s;
        if(s=="add"){
            int a,b;
            cin>>a>>b;
            add(a,b);
        }
        if(s=="recommend"){
            int c;
            cin>>c;
            recommend(c);
        }
        if(s=="solved"){
            int d;
            cin>>d;
            solved(d);
        }
    }

    for(int i=0;i<answer.size();i++){
        cout<<answer[i]<<"\n";
    }

}