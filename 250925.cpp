#include <iostream>
#include <string>
using namespace std;

class circle{           // 객체 생성하는 클래스 설정
    int radius;
    public:
        circle(){return;}
        circle(int r){radius=r;}
        void set_rad(int r){radius=r;}
        int get_rad(){return radius;}
        double get_area(){return radius*radius*3.14;}
        

};

circle getcircle(){         // 리턴하는 것의 자료형이 무엇인가
    circle tmp(30);
    return tmp;         // 리턴하는 값이 객체이기에 함수의 자료형도 객체의 클래스로 정의했다
}

void read_rad(circle &c){           // 매개하는 곳에 있는 변수의 공간을 그대로 사용할게요 라는 뜻
    cout<<"반지름 입력하세요:";
    int n;
    cin>>n;
    c.set_rad(n);
}

// 참조- & 기호 사용한다 -참조란 가리킨다는 뜻( 이미 선언된 변수의 별명 )

// 참조한 변수는 거의 참조된 변수와 동일하다고 보면 된다 (하나를 바꿔도 다른하나도 바뀌게 된다)


void reference(){
    int n=2;
    int &refn=n;     // refn은 n의 별명이며 refn과 n은 동일한 변수로 선언됐다 refn은 변수공간이 존재하는게 아닌 n과 공유
    refn=5;         // n도 5로 변경되었다
    int *p=&refn;       // p는 주소를 저장할것이기에 *변수 사용해주었고 refn의 주소를 담고있다
                        // 이때 refn은 n을 참조하고있기에 n의 주소를 p가 담았다고 볼수있다
    *p=20;              // n=20 refn=20
    int &r=refn;            // 참조변수의 참조변수를 만들수도있다
}

void swap(int &a,int &b){           // 참조변수를 매개변수로 하여 실인자를 참조하여 실인자와 공간을 공유하도록 했다
   int tmp=a;                                 // 포인터로 매개할경우는 실인자의 주소를 넘기는거지만 참조변수로 매개한다면 변수 그자체를 넘기는것과 같다고 볼수있다
    a=b;
    b=tmp;                          // 아래 메인함수를 보면 n과 m을 참조한다고 했는데 이럴경우 a==n b==m으로서 별명으로서 역할을 가진다
                                    // 포인터에 의한 호출 보다는 코드가 가독성이 높아지고 원본의 주소를 가져오지 않아도 되서 편리하다
}

char c='a';
char& find(){               // 리턴하는게 참조변수이기에 리턴하는 변수에대해 이 함수가 그 변수를 참조하겠다는 뜻

    return c;           // find() 함수는 이제 c와 공간을 공유한다
}
char a=find();      // find()는 변수 c를 참조하고있기에이런식으로 변수 a에 'a'를 저장할수있다



char& find2(char s[],int index){            // 배열의 원소를 함수가 참조하겠다

    return s[index];
}

// 어떤 변수에 대하여 어떤 함수를 그 변수에 대한 별명으로서 작용하게 만들수도있다

void reference2(){
    char k[5]="MIKE";
    find2(k,0)='s';             // k라는 배열의 0번째 인덱스에 있는 원소를 참조하였기에 find2(k,0)은 완전히 k[0]와 동일하다
    cout<<k<<endl;
    char &ref=find2(k,2);       // k라는 배열의 2번째 인덱스에 있는 원소를 ref라는 참조변수로 참조하였기에 ref는 완전히 k[2]와 동일하다
    ref='h';
    cout<<k<<endl;





}





int main(){
    circle c1(5);
    circle c2(30);
    c1=c2;          // c1의 내용이 완전히 c2와 같다 하지만 객체가 하나가 된것은 아니다 별개이며 내용물(radius) 만 같을뿐이다

    circle c;
    c=getcircle();       // c에는 tmp(30) 의 정보가 저장된다(객체 치환)
    int n=2,m=9;
    cout<<n<<" "<<m<<endl;
    swap(n,m);          // 위의 함수의 원형을 보면 참조변수가 사용되었는데 이는 a,b가 각각 n과 m의 별명으로서 그 공간을 공유하고있다고 볼수있다
    cout<<n<<" "<<m<<endl;

    circle donut;
    read_rad(donut);        // 메인함수에서 원본을 변경해야하기에 포인터를 쓰거나 참조에 의한 호출을 해야한다        
    cout<<"원의 면적은 "<<donut.get_area()<<endl;
    reference2();

    
}


// 원본을 변경하지 않아도 된다 - 그냥 매개변수
// 원본을 변경하면서 그 주소가 중요하게 쓰인다 - 포인터 매개변수
// 원본의 그 공간을 단지 이용해서 변경하고싶다 - 참조 매개변수