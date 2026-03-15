#include <iostream>
#include <string>
#include <ctime>
#include <cstdlib>      // 난수 발생에 필요
using namespace std;


// c++ 구조체 - 클래스와 동일한 구조와 기능         멤버변수와 멤버함수를 가진다

struct structname{
    private:

    public:

};

structname hi;      // class 사용시와 동일한 방법으로 객체 생성

                // 다른점은 단 하나 기본 디폴트가 public 이냐 private 이냐
                // 그냥 class 쓰자




class Tower{

    public:
        int miter;
    Tower(){            // 기본생성자(객체의 기본정보 생성)
        miter=1;
    }
    Tower(int r){       // 매개변수가 존재하는 생성자
        miter=r;
    }
    int getHeight();        // 멤버함수 선언(실행하고자 하는것)
};


int Tower::getHeight(){     //  리턴 형식도 멤버함수에 포함해야함
    return miter;
}



class Account{

    public:
        string name;
        int id;
        int money;
    Account(string n,int i,int mon){
        name=n;
        id=i;
        money=mon;
    }
    void deposit(int r);
    string getOwner();
    int inquiry();
    int withdraw(int r);


};

void Account::deposit(int r){
    money+=r;
}

string Account::getOwner(){
    return name;
}

int Account::inquiry(){
    return money;
}

int Account::withdraw(int r){
    money-=r;
    return money;

}


// 객체 형성에 계좌를 만들수도 있다



// RAND_MAX 상수는 cstdlib 헤더파일에 선언되어있는 정수로서 32767 이라는 값을 가진다


class Random{
    public:
        Random(){
            return;
        }
        int next();
        int nextinrange(int a,int b);
        int even();





};

int Random::next(){
    return rand();      // 0과 32767 사이의 수
}

int Random::nextinrange(int a,int b){
   return (rand()%(b-a+1))+a;
}
int Random::even(){
    int n=rand();
   if(n%2==1)
        n+=1;
    return n;
}


class Box{
    int width,height;
    char fill;
    public:
        Box(int w,int h){setSize(w,h);fill='*';}
        void setfill(char f){fill=f;}
        void setSize(int w,int h){      //클래스 내에 멤버함수이기에 width에 접근 가능
            width=w;
            height=h;

        }
        void draw();

};

void Box::draw(){
    for(int n=0;n<height;n++){
        for(int j=0;j<width;j++){
            cout<<fill;
        }
        cout<<endl;
    }
}


int main(){

    srand(time(NULL));      // 난수 발생에 필요한 시드 초기화
    Tower mytower;
    Tower seoultower(180);
    cout<<"높이는"<<mytower.getHeight()<<"미터"<<endl;
    cout<<"높이는"<<seoultower.getHeight()<<"미터"<<endl;

    Account a("kitae",1,5000);
    a.deposit(50000);
    cout<<a.getOwner()<<"의 잔액은"<<a.inquiry()<<endl;
    int don=a.withdraw(20000);
    cout<<a.getOwner()<<"의 잔액은"<<a.inquiry()<<endl;
    Random r;
    cout<<" 0에서"<<RAND_MAX<<"까지의 랜덤 정수 10개"<<endl;
    for(int i=0;i<10;i++){
        int n=r.next();
        cout<<n<<' ';
    }
    cout<<endl<<endl<<" 2에서 4까지의 랜덤 정수 10개"<<endl;
    for(int i=0;i<10;i++){
        int n=r.nextinrange(2,4);
        cout<<n<<' ';
    }
    cout<<endl;

    cout<<" 0에서"<<RAND_MAX<<"까지의 랜덤 짝수 정수 10개"<<endl;
    for(int i=0;i<10;i++){
        int n=r.even();
        cout<<n<<' ';
    }

    cout<<endl;

    Box b(10,2);    
    b.draw();       // 그리기
    cout<<endl;
    b.setSize(7,4);     // 크기변경
    b.setfill('^');     // 채울 문자 변경
    b.draw();


}