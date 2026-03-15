#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>            // 랜덤숫자를 위한 시드 초기화
using namespace std;


void string_1(){
    string a="i love c++";
    cout<<a<<endl;
    a.append(" hard ");
    cout<<a<<endl;
    a.insert(2,"really");
    cout<<a<<endl;
    a.replace(2,5,"___");
    cout<<a<<endl;
    string b=a.substr(0,6);             // 문자열의 일부를 인덱스 범위까지 추출해서 새로운 문자열 생성
    cout<<b<<endl;

}

void exercise_1(){

    string str,cpy;                                     // str.clear() 사용시 문자열 완전 삭제
    cout<<"문자열을 입력하세요(빈칸 가능):";
    getline(cin,str);
    for(int i=0;i<=str.size();i++){
        cout<<str<<endl;
        cpy=str[0];
        str.erase(0,1);             // 0번째 인덱스로 부터 1개를 삭제하겠다
        str.append(cpy);
    }
}


void exercise_2(){
    string str;
    int sum=0;
    cout<<"덧셈 문자열을 입력하세요:";
    getline(cin,str);
    while(true){                   // str에 있는 문자열에서 숫자와 덧셈을 하고 문자열 제거하는 함수

        int answer=str.find('+',0);            // 0인덱스부터 +를 찾아가면서 존재하면 그 인덱스를 리턴 없을경우 -1 리턴
        if(answer==-1){                         // 덧셈 문자가 없으면 마지막 숫자이기에
            sum+=stoi(str);
            str.clear();
            break;
        }
        sum+=stoi(str.substr(0,answer));              // erase 와 substr의 두번째 매개변수는 개수를 의미
        str.erase(0,answer+1);

    }
    cout<<"합은"<<sum<<"입니다"<<endl;


}

class Color{
    int red,green,blue;         // 공개하지 않은 
    public:
        Color(){red=green=blue=0;}
        Color(int r,int g, int b){red=r,green=g,blue=b;}                // 생성할때 색깔 숫자 받음
        void setColor(int r,int g, int b){red=r,green=g,blue=b;}        // 생성하고 색깔 설정하고 싶을때
        void show(){cout<<red<<" "<<green<<" "<<blue<<endl;}            // 색깔 숫자 출력함수

};



void example_2(){
    int *arr=new int[5]; 
    double sum=0;                   // new 의 경우 주소를 반환하기에 변수 선언시 * 필요
    for(int i=0;i<5;i++){
        cin>>arr[i];                //cin 의 경우 공백을 기준으로 나누기때문에 띄어쓰기로 숫자를 5개 제공할경우 각각 다른 숫자로 취급해서 따로 저장
        sum+=arr[i];    //
    }
    cout<<sum/5<<endl;
    delete [] arr;                          // 배열 arr를 반환하겠다
}


void example_3(){
    string str;
    cout<<"문자열:";
    int n=0,n1=-1,s=0;
    getline(cin,str);
    for(int i=0;i<str.length();i++){
        if(str[i]=='a'){
            n++;
        }
    }
    while(true){
    n1=str.find('a',n1+1);          //n1+1 의 인덱스부터 끝까지 검사를 하겠다 'a'가 있다면 그 인덱스를 n1에 저장할것이고 없으면 n1에는 -1이 저장된다
    if(n1==-1)
        break;
    s++;

    }

    cout<<"a는"<<n<<"개 있습니다."<<endl;
    cout<<"a는"<<s<<"개 있습니다."<<endl;
}


void example_5(){
    string str;
    cout<<"영문을 입력하세요:";
    getline(cin,str);
    char a=rand()%26+'a';
    cout<<str<<endl;
    int n=rand()%str.length();
    str.replace(n,1,string(1,a));     // 'a' 사용시 char 형이기에 오류발생  string(5,'x'); 의 경우 'x'문자를 5번 사용한 문자열을 만든다
    cout<<str<<endl;                                // char 형을 string으로 변경할때 위에 방식으로 사용
    
}


class Histogram{
    string str;             // 저장할 문자열
    public:
        Histogram(string s){
            for(int i=0;i<s.size();i++){
                s[i]=tolower(s[i]);
                if(s[i]<'a'||s[i]>'z'){
                    s[i]=' ';
                }
            }
            
            str=s;
        }
        void put(string s){
            cout<<endl;
            for(int i=0;i<s.size();i++){
                s[i]=tolower(s[i]);
            }
            this->str.append(s);        
        }
        void putc(char c){
            this->str.append(string(1,c));
        }
        void print(){
            cout<<str<<endl;
            int arr[26]={0};            // 각 알파벳의 개수 저장
            for(int i=0;i<str.size();i++){
                int n=int((char)str[i]-'a');
                arr[n]++;
            }
            for(int i=0;i<26;i++){
               char c=i+'a';
               cout<<c<<"("<<arr[i]<<")"<<endl;
            }

        }

};


void example_13(){

    Histogram elvisHisto("Wise men say, only fools rush in But I can't help,");
    elvisHisto.put("falling in love with you");
    elvisHisto.putc('-');
    elvisHisto.put("Elvis Presley");
    elvisHisto.print();



}
int main(){
    srand(time(NULL));
    Color screencolor(255,0,0);     // 빨강
    Color *p;                       // p에는 color 객체의 주소를 담을것이라는 선언
    p=&screencolor;                 // p는 screencolor 객체를 참조
    p->show();                      // p에 저장된 주소에 있는 객체의 멤버함수 show 불러오기
    Color colors[3];                // 객체 배열 선언
    p=colors;                       // 배열의 이름은 주소를 뜻하기에 이런식으로 참조 설정 가능
    p->setColor(255,0,0);
    p++;
    p->setColor(0,255,0);
    p++;
    p->setColor(0,0,255);              // 객체 배열내의 객체에게 색깔 초기화
    p=colors;                           // 다시 배열의 첫번째 인덱스를 가리키는 주소로 초기화
    for(int i=0;i<sizeof(colors)/sizeof(colors[0]);i++){
        p->show();
        p++;
    }

    example_13();
    


}