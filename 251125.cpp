#include <iostream>
#include <vector>
#include <string>
using namespace std;

// 상속의 개념 - 동적 바인딩으로 객체지향 프로그래밍의 의미를 살리는,, 두 클래스 사이에 부모-자식 의 관계 설정하기 가능
// 클래스간의 계층을 나타내는

class point{    // 2차원 평면에서 한 점을 표현하는 클래스
    int x,y;            // private 로 두 정수를 선언하면 point 클래스의 함수에서만 접근이 가능하다라는 뜻
                        // colorpoint 클래스에서 x,y에 접근하려면 간접적으로 set 와 showpoint 함수를 실행시켜야 접근가능
    public:
        void set(int x,int y){this->x=x,this->y=y;}
        void showpoint(){cout<<"("<<x<<","<<y<<")"<<endl;}

};


class colorpoint : public point{        // 상속 선언 - colorpoint 클래스는 point 클래스를 부모로서 가지는 파생클래스
    string color;
    public:
        void setcolor(string color){this->color=color;}
        void showcolorpoint(){
            cout<<color<<":";
            showpoint();                // 파생된 클래스에서 기본 클래스(부모)의 멤버함수를 불러온 경우
        }
};

class MP3{
    public:
        void play(){;}
        void stop(){;}
};

class Mobilephone{
    public:
        void sendcall(){;}
        void receivecall(){;}
        void sendsms(){;}
        void receivesms(){;}
};

class Musicphone:public MP3,public Mobilephone{     // 다중 상속의 방법 - 기본 클래스를 여러개 상속 선언할수도 있다
    public:
        void dial(){;}
};

int main(){
    point p;
    colorpoint cp;      // p는 point 클래스의 멤버만 가지지만 cp의 경우 point,colorpoint 클래스 모두의 멤버를 가진다
    cp.set(3,4);
    cp.setcolor("Red");
    cp.showcolorpoint();

}