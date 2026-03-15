#include <iostream>
#include <string>
#include <map>
#include <vector>
#include <unordered_map>
using namespace std;

// 쌍의 정보를 저장해야함 - 어떤 정보가 들어오더라도 그와 연결된 정보를 바로 찾을수있게 ( 탐색시간이 짧게 )
// 번호로 정렬된 map과 정렬이 되지않아도 되는 글자 - 번호 쌍의 unordered_map 두개 필요할거같음

// 맞지만 순서대로 이름이 입력되기에 vector를 사용하면 시간복잡도가 줄어든다

int main(){
    int N,M;
    cin>>N>>M;
    string s;
    vector<string> mp1;     // 인덱스 번호 - 포켓몬 이름 
    vector<string> answer;
    unordered_map<string,string> mp2;
    for(int i=0;i<N;i++){
        cin>>s;
        mp1.push_back(s);
        mp2[s]=to_string(i+1);            // 숫자를 string 으로
    }
    for(int i=0;i<M;i++){
        cin>>s;             // 숫자인지 아닌지 체크할 필요 없다
        if(mp2.find(s)!=mp2.end()){     // 포켓몬 이름을 받은것
            answer.push_back(mp2[s]);
        }
        else {                          // 숫자로 받은것
            answer.push_back(mp1[stoi(s)-1]);
        }
    }

    for(int i=0;i<answer.size();i++){
        cout<<answer[i]<<"\n";
    }

}