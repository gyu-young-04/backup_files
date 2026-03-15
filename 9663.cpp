#include <iostream>
#include <vector>
#include <string>
using namespace std;

int sum=0;      // 메인함수와 queen 함수를 모두 이동해야하기에
int N;
vector<vector<int>> v;

// 퀸을 놓으면 1로 표기 

// 이차원 배열이니 vector 로 표현, 모든 경우의 수를 찾는것이니 dfs를 써야하므로 재귀함수를 이용할것인데 
// n행에 queen 놓기를 기준으로 함수안에 n+1행에 queen 놓는 재귀방식을 추가

bool is_safe(int i,int j,const vector<vector<int>>& v){      // 퀸을 놓을수 있는 자리인가
    for(int a=i-1, b=j-1;a>=0&&b>=0;a--,b--){      // 왼쪽대각선
        if(v[a][b]==1)
            return false;
    }

    for(int a=i-1, b=j+1;a>=0&&b<N;a--,b++){      // 오른쪽대각선
        if(v[a][b]==1)
            return false;
    }

    for(int a=i-1;a>=0;a--){
        if(v[a][j]==1)
            return false;
    }
    return true;
}

void queen(int n){    // n번째 행에 queen 을 배치한다
    // 끝까지 간다면 
    // 백트래킹은 결국 재귀함수와 원복의 순서에 따라 구현
    if(n==N) {  // N-1 번째 행까지 다 넣었다면
        sum++;
        return; // 끝내기
    }

   
    for(int r=0;r<N;r++){
        if(is_safe(n,r,v)){     // 퀸을 놓을수 있으면
            v[n][r]=1;
            queen(n+1);
            v[n][r]=0;      // 백트래킹 - 다시 0으로 만들기 -- 딥하게 하나의 queen 배열을 찾게 되면 이 코드가 7개가 자동으로 연속 실행되어 
                            // 이전에 있던 퀸들을 모두 0으로 변경시킨다
                            // 결국 하나의 해를 찾고 배열자체를 초기상태로 만들기 위해서 사용되는게 백트래킹이다
        }
    }

}


int main(){
    cin>>N;
    v.assign(N, vector<int>(N, 0));
    queen(0);   // 0번째 행부터 채워나가는 함수를 실행
    cout<<sum;

}