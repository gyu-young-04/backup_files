#include <iostream>
#include <vector>
#include <set>
#include <map>
using namespace std;

// 훔칠수 있는 보석의 최대 가격이기에 일단 보석들을 가격으로 정렬하는게 필요



int main(){
    ios_base::sync_with_stdio(false);       // 입출력 습관들이기
    cin.tie(NULL);
    multiset<pair<int,int>,greater<pair<int,int>>> mp1;   // 내림차순 정렬 (가격)
    map<int,int> mp2;       // 가방 최대 무게  ,   개수

    int N,K;        // 보석개수 , 가방 개수
    cin>>N>>K;
    int M,V;        // 보석 무게 , 보석 가격
    for(int i=0;i<N;i++){
        cin>>M>>V;
        mp1.insert({V,M});     // 가격으로 정렬이 필요하기에
    }

    // 99 2     65 1      23 5      

    // 9 6      0 8
    // 3 7      2 0

    int c;
    for(int i=0;i<K;i++){
        cin>>c;
        if(mp2.find(c)!=mp2.end())
            mp2[c]+=1;
        else    
            mp2[c]=1;
    }

    //2 1  10 1   2와 10 을 담을수있는 가방 한개씩
    long long sum=0;
    for(auto it=mp1.begin();it!=mp1.end();it++){
        // 99 부터 가방에 넣을수 있는가 체크
        if(mp2.size()==0){
            cout<<sum<<"\n";
            return 0;
        }
        if(it->second<=mp2.rbegin()->first){  // 넣을수 있다면
            int a=mp2.lower_bound(it->second)->first;
            if(mp2[a]==1)
                mp2.erase(a);
            else 
                mp2[a]-=1;
            sum+=it->first;
        }
    }
    cout<<sum<<"\n";

}