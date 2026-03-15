#include <iostream>
#include <cstring> // c언어에서 사용하던 strcpy,strcmp,strlen() 함수들을 저장하고 있는 헤더파일
using std::cout;   // cout에 한해서만 std를 생략하겠다는 말     cout의 이름이 std에 선언된것이다 라는걸 공표
using namespace std; // std라는 이름공간에 있는 모든 이름에 대해 std::를 생략하겠다는말


int main(){

    cout<<"안녕하세요"<<endl;
    int a;
    cin>>a;   // 대충 cin으로 입력받은 값을 a에 저장하겠다는 뜻  cin 과 >> 또한 iostream 에 저장되어 있다 c언어와는 달리 주소가 아닌 변수 그자체 사용
              // >>연산자는 스트림 추출 연산자이며 왼쪽연산자인 객체로부터 데이터를 읽어서 오른쪽 변수에 삽입하는
    cout<<"입력하신 값은"<<a<<"입니다"<<endl;    // 중간에 변수도 출력가능


    char name1[6]= {'a','p','p','l','e',0};
    char name3[6]= "apple";  //기본적으로 배열의 크기는 문자열의 크기에 1을 더한 크기로 한다
    char name4[]="apple";  // 자동으로 크기 6
    cout<<name1<<endl;    //name1은 문자열 "apple"
    cout<<name3<<"   "<<name4<< "  name4의 크기는"<<sizeof(name4)<<"입니다"<<endl;
    // name1 3 4 전부 문자열에 해당

    int n=strlen("happy");  // n에는 5 저장    strlen은 
    cout<<n<<endl;

    char name[6];    //사용자로부터 5개 이하의 문자만 입력받아야한다
    cin>>name;   // 문자열을 입력받는
    cout<<name<<endl;

    return 0;
}
