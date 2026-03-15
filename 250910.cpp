#include <iostream>
using namespace std;

class circle{     // 객체를 만들기 위한 기본 틀
public:  //  클래스 외부로의 정보교환을 위해 멤버변수와 함수를 공개한다는 말    그래야 메인함수에서 불러오기 가능
    int radius;    // 선언부에서 멤버변수 초기화도 가능함
    circle();      // 생성자 함수- circle 클래스에서 생성되는 객체들의 초기상태를 설정해주기 위해서
    circle(int r);  // 생성자 함수 여러가지 생성 가능
    double getarea();   // 멤버함수-객체가 행하는 행동



};     // 클래스에도 ; 필요

circle::circle():circle(1){ };    // 매개변수가 없는 객체를 생성할때 매개변수가 있는 생성자에게 일을 대신 맡긴다는 말  


circle::circle(int r){

    radius=r;   // 매개변수가 있는 생성자로부터 값 받음
    cout<<"반지름 "<<radius<<"인 원 생성"<<endl;

    return;  // 생성자는 리턴값을 가지면 안된다

} //  이 생성자 함수 사용시 반지름은 r로 초기화 그리고 문자출력 후에 객체 생성됨

double circle::getarea(){     // circle 클래스에 있는 멤버함수 작동방식 결정

    return radius*radius*3.14;

}


class Rectangle{
public:
    int width;
    int height;
    int getarea();

};

int Rectangle::getarea(){


    return width*height;    // 리턴값이 존재하기에 함수 정의시에도 리턴형식 지정해야함 int 
}



int main(){
    circle donut;  // donut 이라는 객체 생성 (circle 클래스에 의해)   자동으로 멤버변수와 함수를 위한 메모리가 할당  매개 변수 없는 생성자 호출
    donut.radius=1;
    double area=donut.getarea();
    cout<<"donut의 넓이는"<<area<<"입니다."<<endl;


    circle pizza(30);  // pizza 이라는 객체 생성 (circle 클래스에 의해)   자동으로 멤버변수와 함수를 위한 메모리가 할당  매개 변수 있는 생성자 호출
    double area1=pizza.getarea();
    cout<<"donut의 넓이는"<<area1<<"입니다."<<endl;

    Rectangle rect;
    rect.width=3;
    rect.height=5;
    int Area=rect.getarea();
    cout<<"rect의 넓이는 "<<Area<<"입니다."<<endl;


    // 클래스- 객체 생성을 위한 기본적인 틀  클래스에는 멤버변수와 함수가 존재 하며 이들은 public을 통해서 외부와 소통이 가능해진다

    // 생성자는 기본적으로 객체가 생성되기 전에 객체의 초기상태를 설정할때 필요하며 여러 생성상태를 위해 여러가지 생성자 함수를 만들수 있다

    //생성자함수들 끼리는 서로 위임이 가능하다  생성자 함수는 리턴값을 가지면 안된다  초기값 설정만을 위한 함수이기에



    //





}