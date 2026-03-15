#include <iostream>
#include <vector>
using namespace std;
long long arr[1000001];
long long sum[4000001];

// 트리구조는 배열로서 구현 가능하며 
// 세그먼트 트리 구조를 한번에 파악하는건 직관적으로 어렵다

long long maketree(int start,int end,int n){ //n은 인덱스
    if(start==end)  return sum[n]=arr[start];
    int mid=(start+end)/2;
    return sum[n]=maketree(start,mid,n*2)+maketree(mid+1,end,n*2+1);
}

long long updatetree(long long num,int index,int start,int end,int n){    // num - 더해줄것 index - 변경 목표지점
    if(index>end ||index<start) return sum[n];

    if(start==end)  return sum[n]+=num;  
    int mid=(start+end)/2;
    return sum[n]=updatetree(num,index,start,mid,n*2)+updatetree(num,index,mid+1,end,n*2+1);
    // index가 포함된 sum들 교체해주기
}
long long sumtree(int ans_st,int ans_en,int start,int end,int n){
    if(start>=ans_st&&end<=ans_en)
        return sum[n];
    if(ans_st > end || start > ans_en) 
        return 0;
    int mid=(start+end)/2;
    return sumtree(ans_st,ans_en,start,mid,n*2)+sumtree(ans_st,ans_en,mid+1,end,n*2+1);
}

int main(){

    int N,M,K;
    cin>>N>>M>>K;   // 수의 개수 , 수의 변경횟수 , 구간합 구하는 횟수

    // 백만개나 되는 숫자들에서 숫자들의 합을 구하는 효율적인 방법?
    // 합들의 덩어리들을 트리형태로 저장한다
    // 홀수개일 경우 앞쪽이 더 많게 구성할것임

    vector<long long> answer;

    for(int i=0;i<N;i++){
        cin>>arr[i];
    }   
    maketree(0,N-1,1);        // 배열로 트리구현시 1부터 시작
    for(int i=0;i<M+K;i++){
        long long a,b,c;
        cin>>a>>b>>c;
        if(a==1){
            long long num=c-arr[b-1];
            arr[b-1]=c;
            updatetree(num,b-1,0,N-1,1);
        }
        if(a==2){
            answer.push_back(sumtree(b-1,c-1,0,N-1,1));
        }  

    }

    for(int i=0;i<K;i++){
        cout<<answer[i]<<"\n";
    }

    // n번째 인덱스 의 자식 2*n , 2*n +1

}