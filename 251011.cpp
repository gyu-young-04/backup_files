#include <iostream>
using namespace std;


// friend 선언은 클래스 외부에 존재하는 함수들을 클래스의 멤버함수인것처럼 이용할수있게 만들어준다


class Rect;                     // 이렇게 선언을 해두지 않으면 바로 아래에 있는 equal 함수의 매개변수처리가 불가능해진다
class Rectmanager{          
    public:
        bool equal2(Rect r, Rect s);
};

class Rectmanager2{


};

bool equal(Rect r,Rect s);      
class Rect{
    int width,height;
    public:
        Rect(int w,int h){width=w,height=h;}
        friend bool equal(Rect r,Rect s);               // equal 이라는 클래스 외부 함수를 친구등록해서 클래스의 멤버에 접근가능하게 만든다
        friend bool Rectmanager::equal2(Rect r,Rect s);      // 이런식으로 다른 클래스에 존재하는 멤버함수도 불러와서 친구등록 가능
        friend Rectmanager2;                                // 클래스의 모든 멤버를 프렌드 등록가능

};

bool Rectmanager::equal2(Rect r,Rect s){                    // 이 함수를 클래스에서 구현해버리면 width 와 height 에 접근이 불가하기에 이런식으로
            if(r.width==s.width && r.height==s.height)
                return true;
            else return false;

}



bool equal(Rect r,Rect s){                          // 외부에  
    if(r.width==s.width && r.height==s.height)
        return true;
    else return false;
}


// 다른 클래스에 존재하는 멤버함수도 불러와서 친구 등록이 가능하다



int main(){
    Rect a(3,4),b(4,5);         //  사각형 객체 2개 선언
    if(equal(a,b))
        cout<<"동일"<<endl;
    else cout<<"다름"<<endl;
    Rectmanager c;              // 도우미 객체 생성
    if(c.equal2(a,b))             
        cout<<"동일"<<endl;
    else cout<<"다름"<<endl;

    string d="C";
    string e=d+"++";        // + 기호는 숫자에서는 합을 나타내고 문자열에서는 연결을 나타낸다(연산자 중복)
    cout<<e<<endl;

   
    // 또한 +연산자는  배열을 합치기도 가능하다
    // 연산자 중복은 숫자이거나 객체이어야 가능

    // 연산자 중복은 결국 연산자 함수로서 이루어지는데 +에 새로운 의미를 부여하는것과 같다
    // 연산자 함수는 클래스의 멤버함수일 필요가 있다 왜냐하면 그냥 +와 구분해서 새로운 의미가 부여됐음을 확인해야하기에
    // 따라서 멤버함수로 정하거나 외부함수가 클래스 내에 프렌드 선언이 되어있어야 사용가능하다

}