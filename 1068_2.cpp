#include <iostream>
#include <string>
#include <vector>
using namespace std;
int main(){
    int arr[50];
    int N;
    cin>>N;     // N 개의 값
    for(int i=0;i<N;i++){
        cin>>arr[i];        // cin은 공백을 기준으로 숫자를 받으니 그것을 이용
    }
    int r;          // 제거할 인덱스

    cin>>r;
    arr[r]=-2;
    int a;
// -1 0 0 2 n 4 4 6 6  입력된 인덱스 null
// -1 0 0 2 n n n 6 6  입력된 인덱스의 값을 가지는 인덱스 null
// -1 0 0 2 n n n n n  배열의 값이 가리키는 인덱스 null
// n 0 n 2 n n n n n
// 널이 아닌 수의 개수 세기 - 2


    while(true){
        a=0;
        // 1 3 -2 -1
        for(int i=0;i<N;i++){
            if(arr[i]>=0&&arr[arr[i]]==-2){
                arr[i]=-2;
                a=1;
            }   
            
        }
        if(a==0)    
            break;
    }

    // 1 3 -2 -1
    int cnt=0;
    vector<int> v;
    for(int i=0;i<N;i++){
        if(arr[i]>=0 &&arr[i]!=-2){
            v.push_back(arr[i]);
        }
    }
    for(int i=0;i<v.size();i++){
        arr[v[i]]=-2;
    }
    for(int i=0;i<N;i++){
        if(arr[i]>=0 && arr[arr[i]]==-1)
            arr[arr[i]]=-2;
    }
    for(int i=0;i<N;i++){
        if(arr[i]!=-2)
            cnt++;
    }
    cout<<cnt<<endl;
}

// 결론- 챗gpt에게 상세하게 코드를 분석해서 어디가 문제고 어디가 불안정한지 말해줄래 
// 그리고 반례도 찾아줘 단, 너가 찾아준 반례를 내가 컴파일 했을때 정답이 나온다면 너에게 실망할꺼야
// 이런식으로 작성하면 된다

// 코드에 대한 결론-일부러 반복문과 배열을 사용해보았고
// 배열의 인덱스의 범위를 주의 하고 고정관념에 사로잡히지 말자
// 백준에서 제공하는 예시는 부족하기에 챗 gpt에게 물어보거나 질문게시판을 이용하자
// 이 문제는 dfs bfs를 활용하는거지만 아직 여러 라이브러리 함수들을 학습하지 못했기에 내 딴에 해결책을 도출

// 내가 짠 코드의 초기 문제점으로서 루트를 처리하는방식이 미흡했기에 예시는 여러가지 통과했지만
// 루트가 처음이 아닌 이후에 등장할 경우를 고려하지 않았다