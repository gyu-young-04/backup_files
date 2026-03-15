#include <iostream>
#include <cmath>
using namespace std;

// 2*2  4*4  8*8 

// N-1 * N-1
int cnt=0;      // 방문 순서

void search(int N,long long r,long long c){             // 2의 N승의 배열중에 r행 c열이 나눈 4등분중 어디에 존재하는가

    if(N==0)
        return;
    else if(pow(2,N-1)-1<r&&pow(2,N-1)-1<c) {    // 4번째 방문   3 7 7   +48       2 3 3  +12    1 1 1       0 0 0
        r-=pow(2,N-1);
        c-=pow(2,N-1);
        cnt+=pow(2,N-1)*pow(2,N-1)*3;
        search(N-1,r,c);
    }
    else if(pow(2,N-1)-1<r&&pow(2,N-1)-1>=c) {    // 3번째 방문
        r-=pow(2,N-1);
        cnt+=pow(2,N-1)*pow(2,N-1)*2;
        search(N-1,r,c);
    }
    else if(pow(2,N-1)-1>=r&&pow(2,N-1)-1<c) {    // 2번째 방문
        c-=pow(2,N-1);
        cnt+=pow(2,N-1)*pow(2,N-1);
        search(N-1,r,c);
    }
    else if(pow(2,N-1)-1>=r&&pow(2,N-1)-1>=c) {    // 1번째 방문
        search(N-1,r,c);
    }


    // r,c도 0부터 시작
    // 재귀함수 사용시에는 위에 처럼 조건이 한번 걸리면 다른조건은 검사하지 않아도 되기에 else if를 사용해야한다 그냥 if 사용시 중복으로 조건을 검사할수있다

}

 // pow(2, N-1) 대신 int half = 1 << (N-1); 처럼 비트연산자를 사용하면 2의 N승을 POW를 사용하지 않고 구할수 있다 (pow 계속 호출시 느려짐)  
int main(){

    int N;
    long long r,c;  // r행 c열
    cin>>N>>r>>c;        
    search(N,r,c);    // 2의N * 2의N의 배열중에서 1234 분면중 어디에 존재하는지
                    // 1사분면에 존재한다 - 2사분면인 2의 N-1승 개를 CNT에 더해준다
                    // 정답배열에 숫자 저장

    cout<<cnt<<endl;

}