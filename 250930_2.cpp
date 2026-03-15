#include <iostream>
using namespace std;

// c++에서는 함수의 이름이 같게 중복해서 만들수있다

int sum(int a,int b){
    return a+b;
}

double sum(double a,double b,double c){
    return a+b+c;
}

int sum(int a,int b,int c){
    return a+b+c;
}

// 함수 실행시에 컴파일러가 알아서 구분하기에 괜찮다
// 단, 리턴타입만 다르고 다른게 모두 동일한 경우는 오류가 발생



void star(int a=5){             // 디폴트 매개변수의 경우 매개변수가 여러개일때 마지막에 선언되어야한다
    cout<<a<<endl;              // 디폴트 매개변수란 함수 호출시에 매개변수가 없다면 기존에 정해둔 값을 취한다

}

class Circle{
    int radius;
    public:
        Circle(int r=1){radius=r;}          // 디폴트 매개변수 사용시에 이처럼 생성자 2개를 하나로 표현가능
                                            // 만약 생성자에 매개변수가 없다면 r은 1로 간주하겠다는 뜻
        void get_rad(){
            cout<<radius<<endl;
        }


};

void msg(int id,string text="hello"){           // 2번째 매개변수가 주어지지않으면 디폴트 매개변수인 hello 를 사용하겠다

}



int main(){
    star();             // 매개변수가 없이 함수가 실행된다면 미리 정해둔 디폴트 값인 5가 매개변수의 값으로 여겨진다
    star(10);
    Circle a;           // a는 매개변수가 없기에 디폴트매개변수값인 1이 반지름이 된다
    Circle b(10);
    a.get_rad();
    b.get_rad();



}