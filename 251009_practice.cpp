#include <iostream>
#include <String>
#include <vector>
using namespace std;


int big(int x,int y,int max=100){       // 기본적으로 3번째 매개변수를 비워두면 max는 100으로 인식된다
    if(x>max||y>max)
        return max;
    else{
        if(x>y)
            return x;
        else return y;
    }
}

class Arrayutility{

    public:
        static int* concat(int s1[],int s2[],int size){     // 두 배열의 크기가 동일하고 그 크기가 size라고 가정
            int *p=new int[size*2];
            for(int i=0;i<size;i++){
                p[i]=s1[i];
            }
            for(int i=0;i<size;i++){
                p[size+i]=s2[i];
            }
            return p;
        }
        static int* remove(int s1[],int s2[],int size,int& retsize){    // 불러오는 곳에있는 변수를 참조하기위해 & 연산자 사용
            retsize=size;
            for(int i=0;i<size;i++){
                for(int j=0;j<size;j++){
                    if(s1[j]==s2[i]){
                        s1[j]=-999;
                        retsize--;
                    }
                }

            }
            if(retsize==0)
                return NULL;
            int *p=new int[retsize];
            int *a=p;                   // 초기 p의 시작주소 저장
            for(int i=0;i<size;i++){
                if(s1[i]!=-999){
                    *p=s1[i];
                    p++;
                }
            }
            return a;
        }




};

void num_6(){
    int arr1[5],arr2[5];
    cout<<"정수 5개를 입력하라:";
    for(int i=0;i<5;i++){
        cin>>arr1[i];
    }
    cout<<"정수 5개를 입력하라:";
    for(int i=0;i<5;i++){
        cin>>arr2[i];
    }
    int s;
    int *p1=Arrayutility::concat(arr1,arr2,5);
    int *p2=Arrayutility::remove(arr1,arr2,5,s);            // main 에 존재하는 변수인 s를 다른 클래스에서 참조해서 사용함
    for(int i=0;i<10;i++){
        cout<<p1[i]<<" ";
    }
    cout<<endl;
    cout<<"개수는 "<<s<<endl;
    for(int i=0;i<s;i++){
        cout<<p2[i]<<" ";
    }
}

class Board{
    public:
        static int num;
        static string arr[100];             // 문자열 저장할 공간
        static void add(string s){
            arr[num]=s;
            num++;
        }

        static void print(){
            cout<<"******** 게시판입니다.********"<<endl;
            for(int i=0;i<num;i++){
                cout<<i<<":"<<arr[i]<<endl;
            }
            cout<<endl;
        }
};

int Board::num =0;
string Board::arr[100];             // static 멤버변수를 사용할때는 전역변수로 선언해서 공간을 할당 받아야한다

void num_9(){
    Board::add("중간고사는 감독 없는 자율 시험입니다.");
    Board::add("코딩 라운지 많이 이용해주세요.");
    Board::print();
    Board::add("진소린 학생이 경진대회 입상하였습니다. 축하해주세요");
    Board::print();
}

int main(){
    int x=big(3,5);
    int y=big(300,60);
    int z=big(30,60,70);
    cout<<x<<endl<<y<<endl<<z<<endl;
    num_9();
}