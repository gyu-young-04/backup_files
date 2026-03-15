#include <iostream>
#include <string>
using namespace std;

// 연산자 중복에는 operator 를 사용해서 표현한다

// 리턴타입 operator 연산자(매개변수)       형식으로 선언된다


class Power{
    int kick;
    int punch;
    public:
        Power(int k=0,int p=0){
            kick=k;
            punch=p;
        }
        Power operator+ (Power op2){            // 여기서 op2는 +연산자 뒤에있는 객체를 뜻함 그리고 자연스레 +앞의 객체는 this로 받음
            Power tmp;
            tmp.kick=this->kick+op2.kick;       // this 는 a를 가리키는 포인터
            tmp.punch=this->punch+op2.punch;
            return tmp;                         // 두 객체의 합을 결국 새로운 객체에 결과를 줄것이기에 리턴형태가 객체이다
        }
        void read(){cout<<kick<<" "<<punch<<endl;}


};


int main(){
    Power a(2,3),b(4,6),c;
    c=a+b;                      // + 양쪽에 존재하는게 숫자가 아니면 컴파일러가 연산자 함수가 존재하는지 파악한다
    c.read();

}


// 연산자 중복은 결국 기존에 존재하던 연산자를 새로운 의미로서 활용하기위해서 사용한다
// 함수처럼 작동하는 연산자