#include <iostream>
#include <string>
using namespace std;


class Point{    // 기본 틀 생성
public:   // 변수와 함수를 공개한다 선언
    int x,y;
    Point();  // 기본상태 설정을 위한 생성자1
    Point(int a,int b);  // 기본상태 설정을 위한 생성자2 (매개변수 2개를 받는)



};

Point::Point(){   // 생성자 코드에서 멤버변수 초기화
    x=1,y=2;
}

Point::Point(int a,int b){
    x=a,y=b;
}


int main(){






    
}