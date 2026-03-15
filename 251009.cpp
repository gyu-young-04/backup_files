#include <iostream>
#include <string>
#include <ctime>
#include <cstdlib>
using namespace std;


// static을 사용하는 이유는 전역변수나 전역함수는 캡슐화된것이 아니기에 
// 클래스 안에 static을 사용하여 숨기는 효과가 필요로하기에


class circle{
    int radius;
    static int num_circle;      // 생성된 원의 개수를 측정
    public:
        circle(int r=1){radius=r; num_circle++;}      // 매개변수가 없이 원이 생성되면 반지름은 1로 그리고 생성을 했으니 num 증가시키기
        ~circle(){num_circle--;}                        // 객체인 원이 소멸되니깐
        double get_area(){return radius*radius*3.14;}
        static int get_num_circle(){return num_circle;}     // 모든 객체에서 접근이 가능하게 
};


// static을 공통된 변수와 함수라고 생각하자

int circle::num_circle =0;                      // static 멤버변수의 경우 외부에 변수의 공간을 할당받는 선언문이 필요하다


class updowngame{
    public:
        static int victory_num;
        static int front;           // 답의 범위 앞부분
        static int back;            // 뒷부분
        static void get_range(){cout<<"답은"<<front<<"과 "<<back<<"사이에 있습니다."<<endl;}
                                 // 맞추는 함수가 존재해야하며 정답이 저장된 변수,현재까지 정답이 존재할 범위 지정





};

class person{
    public:
        string name;
        person(string n){name=n;}
        int num;                    // 사람이 생각하는 숫자 저장

};

int updowngame::victory_num = 0;            // static 멤버변수의 경우 전역에다가 선언을 해서 새로운 공간을 할당 받아야한다
int updowngame::front = 0;
int updowngame::back=99;

int main(){
    circle *p=new circle[10];           // new 를 통해서 새로운 공간을 할당받고 그 주소를 리턴할것인데 그 자료형은 circle 객체이며 10개의 객체가 생성이 될것이다
                                        // 그리고 p라는 주소를 저장할 변수를 선언하고 그 첫번째 객체의 주소를 p에 저장할것
                                        // p에는 circle 자료형이 저장될것
    cout<<circle::get_num_circle()<<endl;
    delete [] p;                            // 객체를 소멸시키며 num 도 0으로 회귀
    cout<<circle::get_num_circle()<<endl;
    circle c;
    cout<<circle::get_num_circle()<<endl;
    circle d;
    cout<<circle::get_num_circle()<<endl;

    srand(time(NULL));
    updowngame::victory_num=rand()%100;
    person a("a");
    while(true){
        updowngame::get_range();
        if(a.name=="a"){
            a.name="A";
        }
        else if(a.name=="A"){
            a.name="a";
        }
        cout<<a.name<<": ";
        cin>>a.num;
        if(a.num==updowngame::victory_num){
            cout<<a.name<<"가 승리하였습니다. 답은"<<updowngame::victory_num<<"입니다"<<endl;
            break;
        }
        if(a.num>updowngame::victory_num){
            updowngame::back=a.num;
        }
        else if(a.num<updowngame::victory_num){
            updowngame::front=a.num;
        }
    }

}

// static 멤버 변수와 함수는 객체의 생성 이전에도 불러올수 있어야 하기에 non-static 변수나 함수를 불러올수 없다
