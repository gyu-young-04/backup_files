#include <iostream>
#include <string>
#include <stdio.h>
#include <cmath>
using namespace std;


int main(){
    int n,m,max=-1;            // 자리수 표현
    cin>>n>>m;            // 빈공간 생성   문자열이 숫자로만 되어있다면 그걸 숫자로 여기게 만드는 함수-stoi
    string array[9];                    // 제곱수 찾기 이기에 sqrt 이용하고 배열의 행과 열이 등차를 이룬다라.. 
                                        // ARRAY 에 각각 9자리이하의 숫자문자열 저장할것임

    // 가로로만 이동 세로로만 이동 대각선 1,2,3,4,5 이동?
    // 
    //string str = "12345";
    //int num = stoi(str);       // int로 변환
    for(int i=0; i<n; i++){  
        getline(cin,array[i]);
        cin.ignore();           // 엔터키 무시
                                // 배열 하나에 m개의 숫자 문자열들이 저장  
     }                          //공백없이 숫자 입력 받아서 숫자 하나씩 배열에 저장하기                              
                             // cin 사용하면 한 라인의 수가 숫자 1개로 취급 -> scanf
    for(int i=0;i<n;i++){           
        for(int j=0;j<m;j++){
                                            // array[i][j]에서 만들수있는 수들 검사
                                            // 다음수로 가는 등차의 공차를 반복문으로 구현하자





        }
    }

}

    
// 아직 내가 모르는 여러 방법이 존재하는것 같다 
// c++ 책을 보는게 먼저다 골드 문제푸는것 보다
// 내일부터는 c++ 교재 스피디 하게 나가자


    // 최대로 큰 숫자는 n과 m중 더 큰수의 자리수

    











