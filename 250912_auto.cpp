#include <iostream>
#include <algorithm>    // STL 알고리즘인 sort 사용시에는 이 헤더파일 필요
#include <vector> 
using namespace std;



int main(){

    vector<int> v;
    v.push_back(2);
    v.push_back(5);
    v.push_back(3);
    v.push_back(7);
    sort(v.begin(),v.begin()+4);            // 첫번째 매개변수 - sorting을 시작한 원소의 주소   (2의 주소)      2537 에서 2357로 정렬됨
                                    // 두번째 매개변수 - sorting 범위의 마지막원소 다음 주소  (7 다음 주소)
    sort(v.begin(),v.end());        // 벡터 전체 정렬
    vector<int>::iterator it;       // 벡터내의 원소를 탐색하는 iterator 선언
    for(it=v.begin();it!=v.end();it++)
        cout<<*it;
    cout<<""<<endl;
    for(auto it2=v.begin();it2!=v.end();it2++)          // iterator 선언 없이 auto 를 사용하면 변수의 타입을 알아서 추론하여 결정
        cout<<*it2;
    cout<<""<<endl;


    // 수학에서 이름없는 함수를 람다식이라고 한다 프로그램에서는 이름 없는 익명 함수 라는 뜻으로 쓰인다

    // 약간 함수의 이름이 없는 함수로 이해하면 된다
    [](int x,int y)->int {return x+y;};     // [] :  캡쳐리스트 로서 외부에 선언된 변수를 사용하고자 할때 여기에 선언한다
                                            // [캡쳐리스트](매개변수)-> 리턴타입 {함수내용}         ->리턴타입 은 생략가능
                                            // 람다식의 타입,형식은 컴파일러에게만 알려져있기에 개발자는 auto를 사용해야한다
    [](int x,int y){cout<<"더한 값은 "<<x+y<<endl;}(2,3);       // 함수 정의와 불러오기 한번에
    auto name = [](string x,string y){cout<<"성은 "<<x<<" 이고 이름은 "<<y<<" 입니다"<<endl;};  //name 이라는 변수에 람다식 선언
    name("장","규영");


    
    double pi = 3.14; // 지역 변수

    auto calc = [pi](int r) -> double { return pi * r * r; };       // [pi] : 람다식 밖에있는 변수인 pi를 사용하겠다.

    cout << "면적은 " << calc(3); // 람다식 호출. 28.26출력

}