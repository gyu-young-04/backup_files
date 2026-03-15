#include <iostream>
#include <cstring>  // 문자열 사용시 (배열[])
#include <string>  // string 클래스 사용하기 위함
using namespace std;


int main(){

    char name[4];   //이름이기에 일부러 크기가 4인 배열 설정
    cout<<"이름을 입력하세요:";
    cin>>name;
    cout<<"이름은 "<<name<<"입니다"<<endl;



    cout<<"프로그램 종료 키를 입력하세요."<<endl;
    char password[11];
    while(1){

        cout<<"암호:";
        cin>>password;     // >> 로 입력받을때 공백이 있으면 그전까지 있던 문자를 하나의 문자열로 인식해서 장 규 영 일때 문자열("장")이 저장
        if(strcmp(password,"C++")==0)    // strcmp  - 두 문자열 비교하여 같으면 0을 반환    strcat  -  두 문자열 연결  strcpy  -  문자열 복사
            break;

        cout<<"암호가 틀립니다."<<endl;

    }
    cout<<"정상종료합니다."<<endl;


    char c[100];
    cout<<"주소를 입력하세요:";
    cin.getline(c,100,'.'); // 첫째칸-문자열 저장할 배열   둘째칸- 그 배열의 크기  셋째칸- 어떠한 문자가 입력되면 끝인가를 지정
    // 위처럼 셋째칸을 생략하거나 '\n'으로 지정할시 직전에 cin했던것을 넘어갈때 친 enter랑 중복적용되기에 '.'을 사용하는게 좋아보임
    cout<<"주소는 "<<c<<"입니다."<<endl;
    // 공백이 있는 문자열 출력시에 cin.getline()을 이용   

    //두번째 방법- string 사용 권장    왜냐하면 문자열 크기에 제약이 없어지기때문

    string song("falling in love with you");  // 문자열의 크기를 미리 정할필요 없다
    string elvis("Elvis Presley");
    string singer;   // 문자열 singer (공간 미정 내용 미정)
    cout<<song<<"을 부른 가수는??\n 흰트:"<<elvis[0]<<endl;
    cin.ignore();   //입력 버퍼를 지우기 위해. 입력버퍼는 문자를 입력했을때 그 '\n'이 남아 있어, 
                    // 여러 cin 이나 getline  사용시에 공백문제 해결을 위해 
                    //다음 문자나 문자열을 입력받을때  '\n'값이 입력되어 원하지 않는 결과를 초래할수 있기 때문에 사용
    getline(cin,singer);   // getline 은 string 타입의 문자열 입력받을때 사용
    if(singer==elvis)
        cout<<"맞았습니다"<<endl;

    else cout<<"틀렸습니다"<<endl;


    // 개발자가 만든 헤더파일 사용시 #include "헤더파일" 형식을 따른다

    for (int i=0;i<10;i++){
        for(int j=1;j<11;j++){
            cout<<10*i+j<<"    ";

        }
        cout<<""<<endl;

    }


    return 0;
}