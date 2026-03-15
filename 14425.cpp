#include <iostream>
#include <string>
#include <unordered_set>
using namespace std;

// 정렬할 필요 없이 존재유무만 판단할때는 unordered_set, 중복이 없으므로 set 사용이 맞다



int main(){
    int M,N;
    cin>>M>>N;
    string s;
    unordered_set<string> us;
    for(int i=0;i<M;i++){
        cin>>s;
        us.insert(s);
    }
    int sum=0;
    for(int i=0;i<N;i++){
        cin>>s;
        if(us.find(s)!=us.end())    // 존재한다면
            sum++;
    }
    cout<<sum<<"\n";
}