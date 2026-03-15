#include <iostream>
#include <string>
#include <cstring>
using namespace std;

// 1~99 까지 1~9의 개수-20개        100 넘어가면 01 02 처럼 0의 수가 늘어난다..
// 0의 개수- 9개 

// 00~99 

// 일일히 구하지 않고 큰수에 대해 100을 기준으로 한번 나눗셈을 이용해서 구해보자

void haha(int a,int b,int arr[]);
void num_100(int n,int arr[]){         // 99 이하인 수인 n에 대해 숫자 개수 구하기함수
                                     // 각각의 인덱스에 숫자 더하기
    // 다시 10을 기준으로 나눗셈을 이용하자    95 
    int s=n/10; // 1
    int k=n%10; // 1
    if(s==0&&k!=0){                   // 1자리 일때 
        for(int i=1;i<=n;i++){
            arr[i]+=1;
        }
        return;
    }
    if(s==0&&k==0)
        return;
    arr[0]+=s;                  // 0은 따로 더해주고
    for(int i=1;i<s;i++){      // 10의 자리 변화 먼저 더하기
            arr[i]+=10;
            
    }
    for(int j=0;j<s;j++){        // 1~9 까지 더하는 반복을 몇번 할것인가
            for(int t=1;t<10;t++){
                arr[t]+=1;
            }
    }
    for(int j=1;j<=k;j++){
        arr[j]+=1;
    }
    arr[s]+=k+1;
}

void ha(int r,int arr[]){          // 1~r까지의 숫자개수 구하기     1935
    int a=r/100;    //19    1
    int b=r%100;    //35    0
    int array_cpy[11]={0};
    if(a>0){
        num_100(99,arr);  // 1~99
        num_100(b,arr);
        arr[0]+=11;
        ha(a-1,array_cpy);    // array_cpy에 저장되어있음
        for(int i=0;i<10;i++){
           arr[i] +=100*array_cpy[i];
        }
        memset(array_cpy, 0, sizeof(array_cpy));
        haha(a,b,arr);
        for(int i=0;i<a-1;i++){
            for(int j=0;j<10;j++){
                arr[j]+=20;
            }

        }
    }
    else{
        num_100(b,arr);
    }

}

void haha(int a,int b,int arr[]){         // a라는 숫자에 대해 b+1번 반복해서 배열에 더하기
    while(a!=0){   
        arr[a%10]+=b+1;
        a/=10;
    }
}

int main(){
    long long N,a,b;
    int array_sum[11]={0};
    int array_cpy[11]={0};
    cin>>N;             //N을 193647 라고 하자
    a=N/100;            // a=1936       1
    b=N%100;            // b=47         0
    if(a>0){
        num_100(99,array_sum);  // 1~99
        num_100(b,array_sum);
        if(b<10){               // 00 01 02 0b
            array_sum[0]+=b+1;
            for(int i=0;i<=b;i++){
                array_sum[i]+=1;
            }
        }
        else{array_sum[0]+=11;}
        ha(a-1,array_cpy);    // array_cpy에 저장되어있음
        for(int i=0;i<10;i++){
           array_sum[i] +=100*array_cpy[i];
        }
        memset(array_cpy, 0, sizeof(array_cpy));
        haha(a,b,array_sum);
        for(int i=0;i<a-1;i++){
            for(int j=0;j<10;j++){
                array_sum[j]+=20;
            }

        }
    }
    else{
        num_100(b,array_sum);
    }

    for(int i=0;i<10;i++){
        cout<<array_sum[i]<<" ";
    }

    
}

        // 문제를 해결했지만 많은 함수의 정의 , 재귀의 사용, 과도한 반복문 사용이 아직 남아있음
        // 나는 10의 단위로 끊어서 할생각 안하고 100으로 끊어서 과도하게 복잡해짐
        // [30, 309]가 되면 30~309까지 1의 자리만 봤을 때, 0~9가 공통적으로 28번 등장한다. 
        // 30,31,32, ... ,39 까지 1의 자리 0~9가 10번, 40,41,42, ..., 49까지 10번, ... , 300, 301, 302, ... , 309까지 10번. 
        // 즉 B/10-A/10+1 = 30-3+1 = 28번이 공통적으로 등장하는 것이다. 
        // 1에 자리에 등장하는 0~9를 모두 세었다면, A/10, B/10을 하고 자릿수를 10 곱해준다.     


        // 결국 시간초과를 경계하며 효율적인 코드를 작성하려고 해야한다
        // 반복문으로 냅다 풀기보단
        // 규칙을 찾고 효율적인 풀이를 생각해내는 연습을 하자