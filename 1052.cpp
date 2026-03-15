#include <iostream>
#include <string>
using namespace std;

int countBits(long long x) {
    int cnt = 0;
    while (x > 0) {
        if (x & 1) cnt++;   
        x >>= 1;            // 비트 연산에도 능해야한다
    }
    return cnt;
}

// 9 

int main() {
    long long N;
    int K;
    cin >> N >> K;

    int plus = 0;
    while (true) {
        if (countBits(N) <= K) {
            cout << plus << endl;
            break;
        }
        N++;
        plus++;
    }
}


// 2의 거듭제곱과 관련이 있다는건 알았지만 비트로 해결한다는 결론에는 도달하지 못하였다

// if (x & 1) cnt++;

// x & 1은 x의 최하위 비트(LSB) 를 얻습니다. (비트 단위 AND)        // && 를 사용하면 and 지만 & 한번만 사용하면 양쪽 수의 비트값을 비교하여 and 한다

// 결과가 1이면 cnt를 하나 증가시킵니다.

// 설명: 예를 들어 x = 13(1101₂)이면 첫 반복에서 13 & 1 == 1 이므로 cnt++.

// x >>= 1;

// x를 오른쪽으로 한 비트 쉬프트(즉 1만큼 나눔, LSB 제거)


// 최종 결론 - 항상 최선의 방법을 깨닫기 위하여 문제를 유심히 지켜보고 단순 반복으로 해결하려 하지말자 2의 거듭제곱 등장시 비트연산 생각해내기



