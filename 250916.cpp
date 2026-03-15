#include <iostream>
#include <string>
using namespace std;

class circle{
    int radius;
    public:
        double get_area();
        circle(){
            radius=1;
        }
        circle(int r){
            radius=r;
        }
        void set_radius(int r){
            radius=r;
        }

};

double circle::get_area(){
    return radius*radius*3.14;
}



int main(){

    circle donut;   // donut 객체 생성
    circle *p;      // 자료형이 circle인 이유 - p에는 객체의 주소가 담기기에 객체의 자료형인 클래스의 이름을 앞에 붙여준것
    p=&donut;       // p는 donut 이라는 객체를 가리키겠다 !

    double d=p->get_area();        // -> 연산자 : 객체에 접근할때는 . 연산자를 사용하는것과 달리 객체 포인터에 접근할때는 -> 사용
    cout<<d<<endl;

    circle array[10];           // circle 클래스의 객체 배열 선언   (0~9)까지 10개 생성된다
    array[0].set_radius(10);    // 객체 배열인 array의 0번째 인덱스에 있는 객체에게 반지름 10으로 설정하는 함수를 실행한다
    array[1].set_radius(20);
    cout<<"객체 배열 0번째의 넓이:"<<array[0].get_area()<<endl;
    cout<<"객체 배열 1번째의 넓이:"<<array[1].get_area()<<endl;
    circle *k;
    k=array;                        // 배열이름 그자체는 0번째 인덱스를 가리키는 주소처럼 여겨지기에 & 사용하지 않아도 된다
                                    // 이렇게 되면 k는 배열의 0번째 인덱스에 있는 객체를 가리킨다
    cout<<"포인터를 활용한 객체 배열 0번째의 넓이:"<<k->get_area()<<endl;
    k++;        // 배열의 다음인덱스에 있는 객체를 가리킨다
    cout<<"포인터를 활용한 객체 배열 1번째의 넓이:"<<k->get_area()<<endl;
    k->set_radius(2);                                                               // 포인터는 직접 주소를 가리키기에 원본을 변화시킨다
    cout<<"포인터를 활용한 객체 배열 1번째의 변경된 넓이:"<<k->get_area()<<endl;
    cout<<k[0].get_area()<<endl;                                                // 현재 k가 가리키고 있는 객체가 k[0]이다
    cout<<k[1].get_area()<<endl;

    // 객체를 저장하는 배열을 선언하면 매개변수가 없는 기본 생성자로 통일되서 실행
    // 따라서 매개변수를 받는 생성자만 존재할시에 컴파일 오류가 발생

    cout<<(*k).get_area()<<endl;                // 마찬가지로 현재 k가 가리키고 있는 주소에 있는 객체의 넓이를 불러온다.
    
    // 함수 종료시에 배열의 가장 큰 인덱스에 있는 객체부터 소멸자가 작동되며 사라진다

    circle array2[3]={circle(10),circle(),circle(20)};      // 객체 배열의 생성자를 이런식으로 객체 마다 지정할수 있다

    for(int i=0;i<3;i++){
        cout<<i<<"번째 객체의 넓이:"<<array2[i].get_area()<<endl;
    }

    // 다차원 배열이라고 달라지는건 없다

    // 동적 메모리 할당 - 실행 중에 필요한 만큼 메모리를 할당 받고 필요없으면 반환

    // 동적인 메모리로서 힙이라는 공간에서 빌려오고 반환한다

    int *a=new int(20);         // new 의 경우 int타입의 공간을 힙으로부터 빌려오고 그 주소를 리턴하게 되고
                            // 그 주소를 int형의 자료를 가리키는 포인터로 받아서 저장
                            //기존에 있던 공간인 메모리가 아닌 힙이라는 공간에서 실행중에 공간을 받아오는
                            // 20으로 초기화

    delete a;               // a가 가리키던 주소에 있는 공간을 반환한다.

    circle *b=new circle;         // b는 circle 클래스의 주소를 가리킬것이다 
                                    // new를 통해서 circle 클래스의 객체를 힙으로부터 할당 받는다
                                    // (포인터가 가리킬 데이터의 자료형) *(변수 이름) = new (할당받을 공간에 사용될 자료형)
    (*b).set_radius(5);
    cout<<"b라는 동적할당된 객체저장공간에 있는 객체의 넓이:"<<b[0].get_area()<<endl;


    delete b;                       // 할당받은 객체 공간을 반환


    // 동적 메모리 할당과 반환이 크게 와닫지는 않네

    circle *pp=new circle[5]{circle(),circle(2),circle(3),circle(4),circle(5)};   

     // 5칸 짜리 circle 클래스의 객체를 저장할 배열을 동적으로 생성해서 pp에 그 첫번째 인덱스의 주소를 할당
     // 그리고 그 5칸의 생성자를 지정하기도 가능
    
    for(int i=0;i<4;i++){
    cout<<"배열의"<<i<<"번째 인덱스에 있는 객체의 넓이:"<<pp[i].get_area()<<endl;

    }

    pp[2].set_radius(10);
    for(int i=0;i<4;i++){
    cout<<"배열의"<<i<<"번째 인덱스에 있는 객체의 넓이:"<<pp[i].get_area()<<endl;

    }

    delete [] pp;           // 동적할당 받은 공간이 배열이면 이런식으로 배열을 반환한다.
    circle *c=new circle(15);       //매개변수가 있는 생성자 실행하는 객체를 저장할 공간을 동적할당해서 c에게 그 주소를 준다



      delete c;           // circle(15) 객체 반환


    int n;
    cout<<"생성하고자 하는 원의 개수를 입력하세요:";
    cin>>n;  
    // n개의 객체 저장공간을 동적으로 할당하자
    circle *won2=new circle[n];             // n개의 객체 저장 공간 할당
    for(int i=0;i<n;i++){
        won2->set_radius(i+1);
        cout<<i<<"번째 있는 인덱스의 원의 넓이:"<<won2->get_area()<<endl;
        won2++;         // 다음 인덱스를 가리키도록
    }
    delete [] won2;             // 동적 생성된 배열을 없앨때

    while(true){
         cout<<"반지름을 입력하세요:";
         int num1;
        cin>>num1;               // 입력받은 문자를 각각 num1 num2에 저장
        if(num1<0) break;
        circle *won= new circle(num1);  // new를 통해 힙에 객체를 저장할 공간을 생성하고 그 주소를 리턴한것을 won에 저장
        cout<<"원의 넓이:"<<(*won).get_area()<<endl;    // won이라는 주소에 있는 데이터를 통해 넓이를 구한다
        delete won;         // 동적 할당 받은 공간이 필요없으니 반환        
    }



}