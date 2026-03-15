#include <iostream>
#include <vector>
#include <map>
#include <cmath>
#include <algorithm>
using namespace std;

// 마을과 주민이 쌍의 정보이기에 map 사용해볼까

int main(){

    int N;
    cin>>N;
    map<int,int> data;  // 마을위치,주민 수
    int village,people;
    for(int i=0;i<N;i++){
        cin>>village>>people;
        data[village]=people;       // 검사할 곳은 가장 작은 수의 마을위치부터 가장 큰 마을 위치까지
    }
    // 위치 전부다 검사해야할까? - 그래야 할거같긴해 - 아니래.. 총 주민수의 절반이 되는곳이 최적의 위치라네? 이걸 어케 직관적으로 알아내노
    long long m=9223372036854775807;              // long long 이 표현할수있는 가장 큰수
    int answer;
    for(int i=data.begin()->first;i<data.rbegin()->first;i++){          // rbegin 은 역방향으로의 시작부분
        long long sum=0;
        for(int j=data.begin()->first;j<data.rbegin()->first;j++){
            if(data.find(j)!=data.end()){
                sum+=abs(i-j)*data[j];
            }
        }
        if(m>sum){
            m=sum;
            answer=i;
        }
        else if(m==sum){
            answer=min(answer,i);
        }
   }
   cout<<answer;
}