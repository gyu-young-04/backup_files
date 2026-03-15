#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
#include <iterator>
using namespace std;

// 결국 map과 set은 균형이진탐색트리가 내부적으로 구현되어있다(작동방식)
// map은 쌍의 값을 , set는 중복되지않은 데이터를 저장하기위해서 사용
int depth[300001]={0};  // 깊이를 map에 저장하게 된다면 map 접근시 탐색에 오랜시간이 걸린다

int search(int d,map<int,int>& mp){
    int near_big=-1,near_small=-1;  // 루트노드 입력시에도 성립하게 만들기 위한 초기값      
    auto a=mp.lower_bound(d);       // 반복자 형식이지만 그냥 auto 사용 ,,, lower_bound - 크거나 같은 키 요소의 주소 리턴
    if(a!=mp.end()){      // 더 큰값이 있다    
        near_big=depth[a->first];
    }
      // map에 접근하는 반복자 생성  map 자체는 노드로 저장되어있어서 인덱스 사용하지않는다
           // d라는 값보다 크거나 같은 가장 가까운 요소가 a이기에 그 요소에서 iterator-- 한다면 작거나 같은 가장 가까운 요소가 된다
    if(a!=mp.begin()){    // 더 작은값이 있다
        auto it_pre = prev(a);
        near_small=depth[it_pre->first];
    }
    int num=max(near_big,near_small)+1;
    mp[d]=1;
    depth[d]=num;
    return num;
}
void practice(){
    ios_base::sync_with_stdio(false);   // 입출력 향상 방법
    cin.tie(NULL);

    long long c=0;
    int N;
    cin>>N;
    if(N==0) return;
    int root;
    cin>>root;
    map<int,int> mp;        // <int,int> 데이터,의미없는값 1 - 나는 map의 내부구현방식인 트리구조를 이용하기위함이기에 쌍의 데이터가 필요는 없다
    mp[root]=1;             //   필요없는값
    depth[root]=0;
    vector<long long> v;

    c+=depth[root];
    v.push_back(c);

    for(int i=1;i<N;i++){
        int d;
        cin>>d;
        int num=search(d,mp);      // d라는 숫자와 가장 가까운 큰수 작은수 중에 깊이가 더 깊은 수의 깊이에 1을 더하여 리턴하는 함수
        c+=num;
        v.push_back(c);
    }
    for(int i=0;i<N;i++){
        cout<<v[i]<<endl;           // endl 사용하면 시간초과가 발생? - 뭐고이거 ㅋㅋ
    }
}
int main(){
    practice();
    return 0;
}