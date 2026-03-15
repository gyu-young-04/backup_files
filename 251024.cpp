#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <algorithm>
#include <list>
#include <deque>
using namespace std;

void num_1(){
    map<string,string> m;   // 키와 값 모두 문자열
    m["콜라"]="cola";
    string eng;     // eng 이라는 문자열을 저장할 스트링 생성
    getline(cin,eng);   // 사용자로부터 문자열 받기         getline 사용
    if(m.find(eng)==m.end()){       // 키값으로 map에 접근          find 는 iterator 리턴
        cout<<"없음"<<endl;
    }
    
    
    vector<int> v;
    sort(v.begin(),v.end());    // iterator 범위를 제공해서 정렬    
    auto a=[](int x,int y)->int{return x+y;};       // 람다식 사용방법      대괄호에는 외부변수 선언

}

void insertion_sort(vector<int> &v){
    int size=v.size();
    for(int i=1;i<size;i++){        //    
                                  //     k
        int key=v[i];             // 원본 저장
        int j=i-1;  
                       //  5 3 8 9 6 3  
                       //  j k  
        while(j>=0 && key<v[j]){
            v[j+1]=v[j];
            j-=1;
        }
        // j=-1
        v[j+1]=key;
    }

}

void vector_2(int r,int c){             // 이차원벡터 설정 v[r][c]
    vector<vector<int>> v(r,vector<int>(c));       
    int **M = new int*[r];              // 주소를 저장할 공간 r개 동적할당 그 r도 주소를 저장할것임
    for(int i=0;i<r;i++){
        M[i]=new int[c];    // 공간마다 c의 크기를 가지는 배열의 주소를 입력
    }
    for(int i=0;i<r;i++){
        delete [] M[i];        // 각각 원소 삭제
    }

    delete [] M;

    string s="안녕하세요";
    string s2=s.substr(1, s.length() - 2);      // 부분 추출


}

void num_2(){
    list<int> lt;
    lt.push_back(10);
    lt.push_back(20);
    lt.push_back(30);
    cout<<lt.front()<<endl;     // 인덱스 사용불가능
}


void array_tree(vector<int> v,int *arr){        // 벡터로 숫자를 받아와서 배열 arr 에다가 트리저장
    int size=v.size();      // 1   2,3    4,5,6,7   8,9,10,11,12,13,14,15       11개를 받았다 치고
    // 그냥 0번인덱스 빼고 전부 저장하면됨
    for(int i=0;i<size;i++){
        arr[i+1]=v[i];
    }
}
// 부모 자식노드 인덱스 반환하는 함수는 그냥 사칙연산 수행하면 됨
// arr 에 트리 저장됨

void num_7(){
    vector<int> myVector(20);   // 20개의 메모리 공간할당 
    vector<int> v{1,2,3,4,5,6}; // 직접 정의 가능
    vector<int> v2(10,1);       // 10개의 공간 그리고 1로 전체 초기화
    v.resize(10,5); // 새로생긴 4개의 공간을 5로 채움

     for(auto i=0;i<v.size();i++){
        cout<<v[i]<<" ";

    }
    v.insert(v.begin(),1212);       // 저장할 위치 iterator 에 뭘 저장할지

    for(auto i=0;i<v.size();i++){
        cout<<v[i]<<" ";

    }
    deque<int> dq;
    dq.push_back(1);
    dq.push_back(1);
    dq.push_back(1);
    dq.insert(dq.begin()+1,99);

    list<int> lt;

    lt.push_back(10);
    lt.push_back(20);
    lt.push_back(30);
    lt.push_back(30);
    lt.push_back(10);
    lt.push_back(40);
    lt.push_back(50);
    lt.push_back(10);
    lt.push_back(10);

    lt.remove(10); // 10 원소 모두 제거 20 30 30 40 50

    
    lt.unique();  // 인접한 중복된것 제거   20 30 40 50
}

int main(){
    vector<int> v{5,3,8,9,6,3};
    insertion_sort(v);
    for(int i=0;i<v.size();i++){
        cout<<v[i]<<" ";
    }
    cout<<endl;
    num_7();

}