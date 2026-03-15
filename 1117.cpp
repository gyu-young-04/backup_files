#include <iostream>
#include <string>
#include <vector>
using namespace std;

// 그냥 배열로 5*6 구현할까 아니면 이중 벡터 사용해서 접힘을 구현할까

// 아니면 다른방법?

int main(){
    long long W, H, f, c, x1, y1, x2, y2;
    cin>>W>>H>>f>>c>>x1>>y1>>x2>>y2;           // 8개 숫자 받기
    // 배열을 사용하면 최대크기의 배열을 만들어야하기에 vector 사용
    vector<int> v1(H,1);            // H = 6 개의 숫자를 저장할 곳에 모든 곳이 1로 초기화된 벡터 생성
    vector<vector<int>> v(W,v1);   // W=5 크기의 공간에 모든 곳이 v1 벡터로 초기화된 이중벡터



}