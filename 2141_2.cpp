#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
using namespace std;

// 주민수의 절반에 해당하는 곳이 최적의 장소라는 사실을 알았다면 간단히 해결했을 문제
// 쌍의 정보를 꼭 map으로만 해결하지 않아도 pair 사용하면 된다는걸 깨닫게 해준 문제

int main(){
    int N;
    cin>>N;
    double middle=0;
    vector<pair<long long,long long>> data;       // 쌍의 정보의 경우 pair 또는 map 사용해야한다는 느낌 
    for(int i=0;i<N;i++){
        long long village,people;
        cin>>village>>people;
        middle+=people;
        data.push_back({village,people});
    }
    sort(data.begin(),data.end());
    middle/=2;         // middle 이 중앙값이다
    long long sum=0;
    for(int i=0;i<data.size();i++){
        sum+=data[i].second;
        if(sum>=middle){
            cout<<data[i].first;
            break;
        }
    }
}
