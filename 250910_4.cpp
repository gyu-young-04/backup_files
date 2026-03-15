#include <iostream>
#include <string>
using namespace std;

// 소멸자 - 객체가 사라지기 전에 필요한 작업을 하기위해서 객체가 소멸되는 시점에서 자동으로 호출되는 클래스의 멤버함수
 // ~ 를 사용   생성된 순서와 반대로 소멸



 // 클래스 외부에 객체를 생성할때 생성자가 필요하기에 생성자는 public으로서 공개해야한다

 // inline 함수: 함수의 호출에 따른 오버헤드 발생을 없애기 위해서 함수앞에 선언하게 되면   main에서 사용된 함수가 코드로 변환된다

class circle{
private:      // 공개 x
    int radius;
public:       // 공개 0
    circle(){
      radius=1;      //  이런식으로 클래스의 선언부에 생성자 함수를 구현할수도 있다   이럴경우 자동으로 inline 함수가 된다
    }
    circle(int r);
    double getarea();



};


inline circle::circle(int r){      // 생성자 함수를 클래스 밖에 선언할때는 inline 함수를 붙여야 인라인 선언이 된다
    radius=r;
    return;
}

double circle::getarea(){
     return radius*radius*3.14;

}


inline int odd(int x){    //  반복횟수가 많거나 함수의 호출이 많아질것 같을때 오버헤드를 줄이기위한 inline
    return x%2;
 }

int main(){
    for (int i=0;i<100;i++){
        if(odd(i)==1)
            cout<<i<<" ";
    }
    return 0;
}