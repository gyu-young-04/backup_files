#include <iostream>
#include <math.h>
using namespace std;

int main(){
    int n;
    long long x,y,len;
    cin>>n;
    for(int i=0;i<n;i++){
        cin>>x>>y;
        len=y-x;
        if(len==1){
            cout<<1<<endl;
            continue;
        }
        int k=sqrt(len);
        if(k*k==len){
            cout<<k*2-1<<endl;
            continue;
        }
        else if(k*k+k<len){
            cout<<k*2+1<<endl;
            continue;
        }
        else{
            cout<<k*2<<endl;
            continue;
        }
    }  
}


// 결론-for문을 사용하면 시간이 많이걸려서 비효율적이다 문제를 잘 분석하고 최소한의 반복을 쓰자 
// 이문제에서는 제곱근을 이용한 풀이를 결과들로부터 도출해낼수 있어야했다


//1  1 
//2  1 1 
//3  1 1 1
//4  1 2 1  ㅇ   3  2*1+1
//5  1 1 2 1
//6  1 2 2 1  d        2*2+2              0 2 6 12 20        
//7  1 2 2 1 1         5                                         제곱수 단계업
//8  1 2 2 2 1
//9  1 2 3 2 1  ㅇ  5       2*2+1           sqrt(len)*2-1
//10 1 2 3 2 1 1                            sqrt(len)*2
//11 1 2 3 2 2 1   
//12 1 2 3 3 2 1    d    3*3+3                  3       
//13 1 2 3 3 2 1 1  7                            4
//14 1 2 3 3 2 2 1
//15 1 2 3 3 3 2 1
//16 1 2 3 4 3 2 1  ㅇ  7                   
//20  1 2 3 4 4 3 2 1  d