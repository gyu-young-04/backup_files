#include <iostream>
#include <string>
using namespace std;


void swap1(int a,int b){            // 값에 의한 호출
    int tmp;
    tmp=a;
    a=b;
    b=tmp;                          // 함수 종료시에 a,b는 사라진다(단순 값에 의한 참조이기에 m과 n의 값이 변하는게 아닌 참조만)

}

void swap2(int *a,int *b){
    int tmp;
    tmp=*a;
    *a=*b;
    *b=tmp;   
}


class Circle{           // 객체 생성 클래스

    int radius;
    public:
        Circle(int r){radius=r;}
        Circle(){return;}
        double get_radius(){return radius;}
        void set_radius(int r){radius=r;}

};

void increase1(Circle c){            // 값에 의한 호출이기에 여기서 c의 반지름을 변경하여도 main함수에 있던 실인자의 반지름은 변하지 않는다

    int r=c.get_radius();
    c.set_radius(r+1);
}

void increase2(Circle *c){            // 주소에 의한 호출이기에 여기서 c의 반지름을 변경하면 main에 있던 실인자의 반지름도 변경된다

    int r=c->get_radius();              // c는 주소를 저장하는 변수이기에 -> 사용
                                        // 포인터 변수를 사용하기에 원본 훼손의 위험성 존재
    c->set_radius(r+1);
}

int main(){
    int m=2,n=9;
    swap1(m,n);                     // 함수를 호출하기 전 main 스택에 존재하던 m과 n값이 swap1(a,b) 에서 a와 b에 복사

    swap2(&m,&n);                     // a와 b에 m과 n의 주소가 전달되기에 m과 n이 swap2 함수의 실행도중에 변경될수있다
                                        // 결과적으로 함수 실행 결과 m값과 n값이 서로 바뀌었다(변경)
                                        // 함수가 종료되어도 main에 있던 m,n 이 교환된채로 존재

    Circle wapple(30);
    cout<<wapple.get_radius()<<endl;
    increase1(wapple);
    cout<<wapple.get_radius()<<endl;            // 30이 출력  increase 된 객체는 복사된 객체이기에

    increase2(&wapple);                         // wapple의 주소가 전달됨
    cout<<wapple.get_radius()<<endl;            // 31 출력

                    
    
}


// 값에 의한 호출- 복사하여 전달하기에 함수내의 실인자를 손상시킬수 없다
// 주소에 의한 호출- 실인자의 주소를 넘기기에 의도적으로 실인자의 값을 변경시킬때 사용

// ++ 참조에 의한 호출-