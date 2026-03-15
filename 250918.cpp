#include <iostream>
#include <string>
using namespace std;


class circle{
    int radius;
    public:
        circle(){this->radius=1; }              // this에는 객체 자신의 주소가 저장되어있다 ( 포인터로서의 역할 )

                                                // this 라는건 멤버함수가 호출될때 (클래스 내의 함수?) 자신의 주소를 편리하게 알려주는 
        circle(int r){this->radius=r;}          // this - '이 객체에' 같은 느낌

        double get_area(){return (this->radius)*radius*3.14;}   // this를 통해서 자신의 주소에 존재하는 여러 멤버들에게 쉽게 접근할수있다
        
        circle* return_juso(){                  // 리턴하는값이 주소이기에 * 연산자 붙여주고 리턴하는 주소의 자료형이 무엇인가
            return this;                        // circle 객체 이기에 자료형에 circle 사용
                                                // 어떤 객체의 멤버함수로 불려졌을때 그 객체의 주소가 필요하면 this 사용
        }

        // this는 멤버함수에서만 사용가능 - 당연히 가리키는 객체가 존재해야하기에

    

};



// string 에서는 문자열을 객체 취급     문자열의 크기를 미리 정하지 않아도 된다


void string_1(){
    // 스트링 클래스 동적 생성  새로운 공간 할당

    string *haha=new string("C++");               // new 쓰고 어떤 자료형을 저장할거니? 물어본다 그리고 new는 주소를 리턴하기에 *연산자도 붙여준다
                                            // string 자료형의 공간이 힙으로 부터 빌려와서 동적생성
    haha->append(" 어려워요.");             // haha는 힙에 만든 동적 공간의 주소를 가리킨다 
    cout<<haha<<endl;                       // 이러면 주소를 출력하게됨
    cout<<*haha<<endl;                      // 데이터에 접근
    cout<<haha[0]<<endl;                    // *연산자를 쓰거나 배열처럼 인덱스를 표현하는 방법 두가지 모두 가능   C 출력

    delete haha;                            // 공간 반환

    string name;
    cout<<"이름 입력:";
    cin>>name;              // 공백을 포함시킬수 없다-> getline 사용
    cout<<name<<endl;
    name.append("이 이름입니다.");
    cout<<name<<endl;                       //  문자열은 배열처럼 인덱스로 문자하나하나에 접근 가능
    cout<<name[0]<<endl;                    // 문자열은 배열과 같이 인덱스로 접근 가능

    string address2;
    cout<<"주소 입력:";
    getline(cin,address2,'.');          // \n을 만날때까지 키보드로부터(cin) 입력받는것을 address2에 저장하겠다

                                        // 전에도 그랬지만 이전에 쳤던 엔터가 문제를 일으키기에 '.'으로 변경하겠다
    cout<<address2<<endl;  

    string array[5];                // 문자열을 저장할 배열 5칸짜리 선언
    for(int i=0;i<5;i++){
        cout<<"이름(이름끝에 .을 붙여주세요) :";
        getline(cin,array[i],'.');
    }

    for(int i=0;i<5;i++){
        cout<<array[i]<<endl;
    }
}


int main(){
    circle c1;
    circle c2(3);   // 위 두 객체에서의 this는 각각 자신의 주소를 가리킨다
    cout<<c1.get_area()<<endl;
    cout<<c2.get_area()<<endl;
    cout<<"c2의 주소:"<<c2.return_juso()<<endl;


    string str="I LOVE";    
    str.append(" C++");          // string 문자열에 추가로 문자를 더해줄때 사용
    string address("대구 달서구 선원로 137");       // 이런식으로 괄호를 이용하여 초기화도 가능
    string copy(address);                          // 괄호에 이런식으로 변수가 들어가기도 함

    cout<<str<<endl;
    cout<<address<<endl;
    cout<<copy<<endl;
    cout<<"문자열의 길이:"<<str.size()<<endl; 
    
    // 
    string name1="kitae";
    string name2="kito";
    int n=name1.compare(name2);       // 같으면 0 name1이 사전적으로 앞이면 음수 뒤면 양수              compare append insert erase replace find stoi
    if(n==0) cout<<"동일"<<endl;
    else if(n<0) cout<<name1<<"이"<<name2<<"보다 먼저 나옵니다"<<endl;
    else if(n>0) cout<<name2<<"이"<<name1<<"보다 먼저 나옵니다"<<endl;
    string a("I");
    a.append(" LOVE YOU");          // 문자열 이어붙이기
    cout<<a<<endl;
    string b(" am ionman");
    cout<<a+b<<endl;                // 이런식으로 덧셈뺄셈으로도 문자열 합치기 가능
    a.insert(2,"really ");          // a의 인덱스 2인곳에 문자열을 추가하겠다
    cout<<a<<endl;
    a.replace(2,11,"hahaha");            // 2부터 9인덱스에 있는 문자열을 이 문자열로 바꾸겠다
    cout<<a<<endl;
    a.erase(0,8);                       // 0부터 7인덱스 까지의 문자열을 삭제하겠다
    cout<<a<<endl;
    cout<<a.find('Y')<<endl;            // a에서 Y가 있는 인덱스를 리턴 만약 찾는 문자열이 없으면 -1값 리턴
    string year={"2014"};
    int n2=stoi(year);                  // 문자열에 있는 숫자를 진짜 숫자로 취급할때 사용하는 함수

    string hello("hello");
    for(int i=0;i<5;i++){
        hello[i]=toupper(hello[i]);                // hello의 문자열이 전부 대문자로 바뀐다
    }
    cout<<hello<<endl;
    int len=hello.length();                             // 문자열의 길이
    cout<<isalpha(hello[0])<<endl;                        // 문자인가? yes 1리턴
    cout<<isdigit(hello[0])<<endl;                          // 숫자인가? no 0리턴




}