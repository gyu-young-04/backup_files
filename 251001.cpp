#include <iostream>
#include <string>
using namespace std;


// 매개변수는 double인데 int타입인 정수를 매개변수자리에 두더라도 일반적으로는 컴파일러가 형변환하여 문제없게 만든다
// 하지만 중복된 이름의 함수가 존재할때 어떤 자료형으로 변환할지 모르기에 오류가 발생된다

// int add(int a,int b)
// int add(int a,int &b) 의 경우 두함수는 모호성을 가진다

// 함수를 불러올때 값에의한 호출과 참조에 의한 호출이 같은 방식으로 매개변수를 넘겨받기 때문

// 디폴트 매개변수가 두 함수의 차이를 만들어 낼때도 모호성이 발생할수 있다

// static - 영역이 어디인가를 명확히

// 객체에서 static 멤버의 경우 객체의 탄생 이전에 생성되어있으며 객체의 소멸과는 관계가 없다
// 객체와 생명주기를 같이 하지않는다
// static 멤버의 경우 클래스당 하나만 가지며 모든 객체가 공유하는 (공기)


class Person{               // 사람이라는 객체를 만들어내는 클래스
    int money;
    void addMoney(int M){       // 객체 마다 존재하는 멤버변수인 money값 변경할때 사용할 함수
        this->money+=M;
    }
    public:                         // 기본적으로 static은 private하기에 공개해줘야한다
        static int sharemoney;      // 공금 - static 멤버로 선언하였기에 모든 객체가 공유
        static void addshared(int n){       
            sharemoney+=n;
        }

// 약간 static 을 모든 객체가 접근할수있게 만들어주며 하나만 생성된다고 이해


// static을 객체에 접근할수 있게 하지만 객체의 존재유무와는 관계없이 이전부터 존재해오게 만드는 선언?


};

int Person::sharemoney=10;      // static 변수는 프로그램의 전역공간에 선언해야한다 - 공유하니깐

                                //money는 객체마다 생성되지만(개인 돈) 
                                // sharemoney는 static 멤버변수로서 단 한개만 생성되어 모든 객체가 공유
                                // 모든객체가 sharemoney와 addshared 함수를 자신의 멤버로 여긴다


int main(){
    Person::addshared(10);          // 어차피 static 멤버함수나 변수는 객체의 생성과 상관없이 선언과 동시에 이미 존재하기에 
                                    // 객체가 만들어지기 전에도 접근할수있다

    Person lee;
    lee.sharemoney=500;             // static은 객체 하나하나에서 접근이 가능하다 
    Person::sharemoney=400;          // 어차피 클래스당 하나의 값이기에 클래스로부터 불러올수도 있다

}