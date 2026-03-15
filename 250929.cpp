#include <iostream>
#include <string>
#include <cstring>
#
using namespace std;


class Person {
    int id;
    char *name;     // 주소를 저장할 포인터변수
    Person(const Person& p);                    // 복사 생성자 선언
    Person(int id,const char* name);
    ~Person();                  // 소멸자 선언

    // 얕은 복사 - 복사시에 name이 가리키는 공간에 있는 메모리를 동일하게 가리키게 되어 문제를 유발
    // 깊은 복사 - 복사시에 기존에 존재하던 name이라는 공간이 아닌 새로운 공간을 할당받아 동일한 내용으로 복사되기에 문제가 없다
};

Person::Person(const Person& p){        // 깊은 복사 생성자 만들기      p라는 기존에 존재하던 객체를 참조한다
    this->id=p.id;      // 포인터가 아니기에 그냥 복사
    this->name= new char [strlen(p.name)+1];        // p에 존재하던 name 문자열의 크기만한 공간을 새로 동적 할당해서 복사된 객체에 제공
    strcpy(this->name,p.name);                      // p에 존재하던 name 문자열을 복사하여 전달
    // 새로 공간이 할당되었기에 포인터 멤버변수가 같은 공간을 가리키지 않아 문제가 없다

}

// 복사생성자를 설정해두지 않으면 디폴트 복사생성자가 만들어져 얕은 복사가 이루어지기에 문제를 발생시킬수 있다
// 가능하면 깊은 복사생성자를 만들자

// 객체가 그냥 치환될때는 복사생성자가 작동하지않지만 선언과 동시에 객체로 초기화시 자동으로 디폴트 복사생성자가 실행

// 값에 의한 호출로 객체를 매개할때,리턴하는 자료형이 객체일때 둘의 경우 존재하던 객체를 복사하여 전달하기에 복사생성자가 실행된다
// 이때 복사 생성자가 없다면 디폴트 복사생성자가 실행되기에 주의해야한다

Person::Person(int id,const char* name){        // name은 주소를 저장할 포인터 변수이고 지금 문자열을 저장할 공간이 선언되지 않았기에 동적할당하는 생성자
    this->id = id;
    this->name=new char [strlen(name)+1];       // 어쨌든 new 라는건 새로운 공간을 만들어서 그 주소를 리턴하기에 포인터 변수가 필요로한다
    strcpy(this->name,name);
}

Person::~Person(){
    if(name)
        delete [] name;     // name이라는 공간이 존재한다면 그것을 반환해라

}

class Circle{           // 복사 생성자 - 객체 생성시에 원본 객체를 복사하여 생성
    int radius;         // 복사생성자는 클래스당 한개만 선언가능 매개변수도 하나, 자기 클래스에 대한 참조(별명)로 선언된다
    public:
        Circle(){return;}
        Circle(int r){radius=r;}
        Circle(const Circle& c);        // 복사생성자 선언 - const는 변경불가능하게 상수화 시킨다는 뜻으로서 여기 함수에서 c의 원본은 변경 불가능하다는 뜻
        void set_rad(int r){radius=r;}
        double get_area(){return radius*radius*3.14;}

};

Circle::Circle(const Circle& c){        // 복사생성자 구현          어떤 객체가 생성되면 그 객체를 c가 별명으로서 참조한다

                                        // 여기서 const를 사용하면 c를 별명으로 가지는 원래 객체를 이 함수에서 변경시킬수 없게된다(원본 보호)

    this->radius=c.radius;          // this는 관련된 객체의 주소를 가리킨다

}

// 복사생성자를 클래스에 선언하지 않고 불러내면 기존에 존재하던 객체의 각 멤버변수가 그대로 전달되는 함수가 자동으로 생성된다
// 디폴트 복사 생성자 - 얕은 복사(모든 멤버가 그대로 전달되기에 공간 공유의 문제 발생)(포인터 변수가 없으면 얕은 복사도 문제는 없다)

// 만약 얕은 복사로 인해 동적할당된 공간을 가리키고있는 두가지 객체의 멤버변수들은 소멸자가 작동할때 같은 공간을 2번이나 반환하게 되기에
// 비정상 종료 발생

void half(double& a){       //매개변수를 그대로 가져오겠다
    a/=2;
}

bool bigger(int a,int b,int &big){
    if(a>=b)
        big=a;
    else 
        big=b;
    if(a==b)
        return true;
    else
        return false;
}
char& find(char a[],char c,bool& success){      // 함수 자체가 어떠한 변수를 참조할수있음을 드러내며 success는 3번째 매개로 온 변수의 별명
    for(int i=0;i<strlen(a);i++){
        if(a[i]==c){
            success=true;
            return a[i];        // 문자 c가 있는 공간인 a[i]를 참조하겠다
        }
    }
    return a[strlen(a)];            // 없다면 null 공간 참조
}

int main(){
    Circle src(30);         // 반지름이 30인 원 객체 생성
    Circle dest(src);       // src라는 객체를 c가 참조해서 dest라는 객체를 생성할때 이용     c는 src의 별명으로서 작용한다
    double n=20;
    half(n);
    cout<<n<<endl;    // 10이 출력되게 하라
    int a,b;
    cin>>a>>b;
    int big;
    bool ha=bigger(a,b,big);
    if(ha==false)
        cout<<big<<endl;
    char s[]="Mike";
    bool k=false;
    char &loc=find(s,'M',k);        // find 함수는 'M'이 존재하는 공간에대한 참조를 리턴했으며 이를 loc 변수가 별명이 되었다
    if(k==false){
        cout<<"M은 없다"<<endl;
        return 0;
    }
    loc='m';        // 별명을 통해 문자열에 접근하여 변경
    cout<<s<<endl;

}