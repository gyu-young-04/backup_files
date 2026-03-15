#include <iostream>
#include <string>
#include <vector>
#include <algorithm>        // sort (정렬) 사용시에 필요
#include <cmath>            // seil (올림)
using namespace std;

int main(){
    int N,arr_n[50],M;
    cin>>N;
    for(int i=0;i<N;i++){       // 크레인의 무게 제한 입력받기
        cin>>arr_n[i];
    }
    sort(arr_n,arr_n+N);          // 오름차순 정렬      정렬의 매개변수 두가지는 주소값을 가져야한다 
    int a;
    vector<int> v;
    cin>>M;
    for(int i=0;i<M;i++){       // 크레인의 무게 제한 입력받기
        cin>>a;
        v.push_back(a);
    }
    sort(v.begin(), v.end(),greater<int>());       // 내림차순 정렬
    int cnt=0;
                        // 크레인이 이미 자리가 찼음을 표현하는법?


    if(arr_n[N-1]<v[0]){
        cout<<-1<<endl;
        return 0;
    }        // 크레인이 못드는 상자가 존재한다면    
    vector<int>::iterator it;
    it=v.begin();
    while(true){
        // arr_n[N-1]이 사용할 상자 찾기
        if(v[0]<=arr_n[0]){
            cnt+=ceil((double)v.size()/N);
            break;
        }

        // N=2 M=5
        // 7 10
        // 1    cnt=3;
        for(int i=N-1;i>=0;i--){            // 크레인 하나하나 상자 매치시키기
            for(int k=0;k<v.size();k++){
                if(arr_n[i]>=v[k]){
                    it=v.erase(it);
                    break;
            
                }
                else
                    it++;
                    // 1
            }
            
            it=v.begin();
            if(v.size()==0)
                break;

        } 
        if(v.size()==0){
                cnt++;
                break;
        }
        cnt++;
    }

cout<<cnt<<endl;
    // 크레인 무게 제한 입력받아서 오름차순으로 정렬 

    // arr 23 25 28 32            무게가 가장 무거운 상자부터 처리하면 시간복잡도 줄어들것같다

    // 

    // vector 32 27 24 20 18 16 10 7 5 2
}


// 이 코드의 개선방안 - vector 를 사용한건 좋지만 vector에서 erase 함수를 사용하면 전체 벡터를 밀어내는 O(M) 연산이 발생 (비효율)

//  해결방안 -> 없애지말고  vector<bool> moved(M, false); // 박스 옮겼는지 체크

// 이런식으로 bool 타입의 벡터를 이용할수 있다 그리고 벡터 정의할때 공간의 크기와 값을 지정할수있다

// vector<자료형> v(크기, 초기값);      초기값= 모든 벡터에 채울 값

// erase를 사용해서 시간복잡도가 올라갔지만 744ms가 걸려 문제의 조건에는 충족시켰다
