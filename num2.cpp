#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <algorithm>    // sort 정렬 사용시 필요
#include <cmath>
using namespace std;


int main(){
    vector<int> v;  // 이때 공간은 정해지지 않았음
    v.push_back(1);
    v.push_back(2);
    v.push_back(3);
    v.push_back(4);
    v.at(2)=5;          // 1 2 5 4
    v[2]=7;             // 1 2 7 4
    int n= v.size();        // 4
    sort(v.begin(),v.end());
    vector<int>::iterator it;       // it 는 int 자료형을 다루는 벡터의 원소를 가리키는 포인터
    it=v.begin();                   // 벡터 시작부분 가리킴
    map<int,string> m;             // 키는 정수형 값은 문자형인 map 설정
    m[0]="안녕하세요";
    m[1]="숫자는 인덱스가 아닌 키 입니다";
    cout<<m[0]<<" "<<m[1]<<endl;
    m[2]="하하하";



    // 쌍으로된 정보를 저장한다는 점에서 배열과는 다르지만
    // 결국 정보 쌍을 저장하며 공간이 지정되어있지는 않고 
    // 사전과 유사한 자료구조라 생각하면 된다
    // 사용자로부터 숫자가 아닌 문자열을 받을때는 getline(cin,s); 이용
    // map에서는 삽입 순서와 관게없이 key의 순서가 자동으로 정렬되기에 편리
    // begin 과 end도 사용이 가능하다
    // map의 구조를 머리속에 구현해두면 이해하기 편리 사용하기 편리
    // 자동정렬된다는 것이 사용하는 큰 이유이다

    // string s;
    // getline(cin,s);         // 사용자로부터 문자열을 입력받아서 s에 저장

    // sort(시작주소,마지막원소 다음 주소)
    // sort
    // sort(v.begin(),v.end()) 로 자주 사용 (벡터 전체 정렬)

    // sort는 두 매개변수에 주소를 받는다

    // auto 의 경우 자료형을 자동으로 추론해서 맞춰준다

    auto pi = 3.14;     // pi가 double 형 타입으로 선언된다


    // 수학에서 이름없는 함수를 람다식이라고 한다 프로그램에서는 이름 없는 익명 함수 라는 뜻으로 쓰인다

    // 약간 함수의 이름이 없는 함수로 이해하면 된다
    [](int x,int y)->int {return x+y;};     // [] :  캡쳐리스트 로서 외부에 선언된 변수를 사용하고자 할때 여기에 선언한다
                                            // [캡쳐리스트](매개변수)-> 리턴타입 {함수내용}         ->리턴타입 은 생략가능
                                            // 람다식의 타입,형식은 컴파일러에게만 알려져있기에 개발자는 auto를 사용해야한다

    // 이런식으로 부르면 함수를 사용할수 없게 된다
    // 함수의 이름이 없기에 부르기 곤란하다
    // 이름없는 함수로서 간단한 동작을 코드 안에서 바로 정의할 때 아주 유용

    [](int x,int y){cout<<"더한 값은 "<<x+y<<endl;}(2,3);       // 함수 정의와 불러오기 한번에
    auto name = [](string x,string y){cout<<"성은 "<<x<<" 이고 이름은 "<<y<<" 입니다"<<endl;};  //name 이라는 변수에 람다식 선언
    name("장","규영");

    // 람다식은 이름이 없는 함수로서 이름이 없기에 불러오기 곤란하다
    // 그래서 auto를 사용하여 일반 변수에 저장하여 함수이름으로 여겨지게 만든다
    // 위에서 name이라는 변수가 결국 람다식의 함수 이름으로서의 역할을 하는것과 유사하다


    vector<int> nums = {1, 2, 3, 4, 5};
    auto f=[](vector<int>& k,int j){for(int i=0;i<k.size();i++){k[i]=pow(k[i],j);};};    // f는 함수이름으로서 활용 
    // 결국 람다식도 함수이기에 참조 연산자 사용하지않으면 nums는 변하지않는다
    f(nums,3);
    for(int i=0;i<nums.size();i++){
        cout<<nums[i]<<" ";
    }
    






}