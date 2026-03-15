#include <iostream>
#include <vector>
#include <unordered_set>      // 중복없는 것 필요
#include <set>
using namespace std;

int main(){
    int N,M;
    cin>>N>>M;
    int num;
    int now=1;      // 
    vector<int> answer;
    int sep;    // now 복제저장
    unordered_set<int>  p0;     // 0 저장
    unordered_set<int>  p1;
    set<int> pp1;           // 명소를 정렬하기 위함

    // 일일히 length를 증가시켜가며 탐색한다면 시간복잡도가 커지기에 
    // 정렬된 map에서 사용가능한 함수 사용- lower_bound(A)  : A보다 크거나 같은 가장 가까운 원소의 주소 리턴


    for(int i=1;i<N+1;i++){
        cin>>num;
        if(num==0){
            p0.insert(i);
        }
        else {
            p1.insert(i);
            pp1.insert(i);
        }
    }

    for(int i=0;i<M;i++){
        cin>>num;
        if(num==1){
            cin>>num;
            if(p0.find(num)!=p0.end()){
                p0.erase(num);
                p1.insert(num);
                pp1.insert(num);
            }
            else if(p1.find(num)!=p1.end()){
                p1.erase(num);
                pp1.erase(num);
                p0.insert(num);
            }
            continue;
        }
        else if(num==2){
            cin>>num;
            now+=num;
            now%=N;
            if(now==0)
                now=N;
            continue;
        }
        else if(num==3){
            sep=now;
            if(p1.size()==0){
                answer.push_back(-1);
                continue;
            }
            else{       // 명소가 어딘가 존재함 
                auto it=pp1.lower_bound(now);   // 현재위치에서 명소중 가장 가까운 이상의 값의 주소 저장
                if(it==pp1.end()){      // 더 큰수가 없다면
                    it=pp1.lower_bound(1);
                    answer.push_back(N-now+*it);
                }
                else answer.push_back(*it-now);
            }
        }
    }
    for(int i=0;i<answer.size();i++){
        cout<<answer[i]<<"\n";
    }
}