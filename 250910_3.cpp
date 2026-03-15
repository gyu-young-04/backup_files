#include <iostream>
#include <string>
using namespace std;


class Rectangle{    // 클래스 이름으로서 아래의 내용들을 각각의 객체가 가지게 되는 정보다
public:                 // 자꾸 깜빡깜빡 하는데 public 을 사용함으로써 class의 기본정보들을 class 밖에서 사용가능해진다
    int width,height;
    Rectangle();    // 생성자는 리턴값이 없다     // 생성자- 생성되는 객체의 초기 상태를 결정하기 위한 수단
    Rectangle(int a);
    Rectangle(int w,int h);
    bool IsSquare();   // bool은 논리값을 나타내는 타입  (참,거짓)
    ~Rectangle();  // 소멸자로서 객체가 사라지기전에 실행되는 멤버함수

};


Rectangle::~Rectangle(){
    cout<<"높이가"<<height<<"인 사각형 소멸"<<endl;    //  클래스 내에 존재하는 멤버변수는 사용가능
}

Rectangle::Rectangle(){
    width=height=1;

}
Rectangle::Rectangle(int a){
    width=height=a;

}
Rectangle::Rectangle(int w,int h){
    width=w;
    height=h;

}


bool Rectangle::IsSquare(){    // 멤버함수이기에 클래스이름 선언 필요
    if(width==height)
        return true;
    else return false;

}



int main(){

    Rectangle rect1;
    Rectangle rect2(3,5);
    Rectangle rect3(3);
    if(rect1.IsSquare()==1)
        cout<<"rect1은 정사각형입니다."<<endl;
    if(rect2.IsSquare()==1)
        cout<<"rect2은 정사각형입니다."<<endl;
    if(rect3.IsSquare()==1)
        cout<<"rect3은 정사각형입니다."<<endl;

    return 0;    // main 함수 종료시에 이전에 생성되었던 객체들이 생성된 순서와 반대로 소멸한다


}