#include <iostream>
#include <vector>
#include <unordered_set>
#include <string>
#include <set>
using namespace std;

// 정렬이 필요없고 존재유무만 판단하기에 unordered_set 사용하면 좋아보인다


int main(){
    int N,M;
    cin>>N>>M;
    string s;
    unordered_set<string> us1;      // 첫번째는 저장하고 두번째 정보는 첫번째 존재유무 판단하기만 하면 된다
    for(int i=0;i<N;i++){
        cin>>s;
        us1.insert(s);      // 삽입
    }
    int n=0;
    set<string> v;
    for(int i=0;i<M;i++){
        cin>>s;
        if(us1.find(s)!=us1.end()){ // 존재한다면
            v.insert(s);
            n++;
        }
    }
    cout<<n<<"\n";
    set<string>::iterator it;
    for( it=v.begin();it!=v.end();it++){
        cout<<*it<<"\n";
    }
}