#include <iostream>
#include <string>
#include <cstring>
using namespace std;

class Myintstack{
    int *p;         // 스택 메모리로 사용할 포인터
    int tos;        // 스택의 꼭대기
    int size;       // 스택의 최대크기

                    // 포인터 변수가 멤버인 경우가 존재하기에 복사생성자 사용시에 공간을 새로 할당해서 가리키게 해야한다
    public:
        Myintstack(){tos=-1;}   // 생성자  공간 생성시 원소가 없기에 꼭대기를 -1로 정의한다
        Myintstack(int size);
        Myintstack(const Myintstack& s);        // 복사생성자로서 s 객체의 값들은 변하지 않게 하고 참조하겠다
        ~Myintstack();
        bool push(int n);
        bool pop(int &n);       // 변수 n이라는 별명으로 매개변수를 참조

};

Myintstack::Myintstack(int size){
    this->size=size;
    p=new int [size];       // 새로이 size 크기만한 공간을 동적할당 받는다
    tos=-1;

}
Myintstack::~Myintstack(){
    if(this->p)
        delete p;
}

Myintstack::Myintstack(const Myintstack& s){
    this->size=s.size;
    this->tos=s.tos;
    this->p=new int [this->size];       //  새로이 공간 할당

    for(int i=0;i<s.tos;i++){             // 원소 복사
        this->push(*(s.p+i));
    }


} 

bool Myintstack::push(int n){       // 클래스 내부의 함수임을 선언해야 배열과 멤버변수에 접근가능
    if(tos==9){                    // 
        return false;
    }
    else {
        *p=n;
        tos++;
        return true;
    }
}
bool Myintstack::pop(int &n){       // 참조 매개변수 사용 
    if(tos==-1){
        return false;
    }
    else{
        n=*p;
        tos--;
        return true;
    }
}

void num_7(){
    Myintstack a;
    for(int i=0;i<11;i++){
        if(a.push(i)) cout<<i<<' ';     // 스택에 푸시 성공했으면 출력
        else cout<<endl<<i+1<<" 번째 stack pull"<<endl;
    }
    int n;
    for(int i=0;i<11;i++){
        if(a.pop(n)) cout<<n<<' ';     // 스택에서 pop  성공했으면 출력
        else cout<<endl<<i+1<<" 번째 stack empty"<<endl;
    }
    cout<<endl;

}

void num_8(){
    Myintstack a(10);
    a.push(10);
    a.push(20);
    Myintstack b=a;     // 복사생성 - 복사생성자 호출
    b.push(30);

    int n;
    a.pop(n);
    cout<< "스택 a에서 팝한 값 "<<n<<endl;
    b.pop(n);
    cout<<"스택 b에서 팝한 값 "<<n<<endl;

}


// char 를 사용하면 공간을 미리 할당해야하고 복사시에도 일일히 해야하지만
// string은 초기에 공간을 지정하지 않고 간단히 문자열을 복사할수도있다
// 동적배열할당 자체가 필요가 없어진다


class Book{
    string title;    // 제목 문자열
    int price;      // 가격
    public:
        Book(string title,int price);      // 여기서 매개하는 문자열은 절대로 변하지 않는다
        ~Book();
        void set(string title,int price);
        void show(){cout<<title<<' '<<price<<"원"<<endl;}       


};

Book::Book(string title,int price){
    this->title=title;
    this->price=price;
}

Book::~Book(){
    // 동적할당 받을 필요가 없는 string을 사용하였기에 내용이 필요가 없다
}

void Book::set(string title,int price){
    this->title=title;
    this->price=price;
}

void num_11(){
    Book cpp("명품C++",10000);
    Book java=cpp;
    java.set("명품자바",12000);
    cpp.show();
    java.show();
}

// const는 변수가 변하지 않음을 시사



int main(){



}