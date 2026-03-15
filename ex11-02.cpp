#include <iostream>
#include <queue>
#include <list>
using namespace std;


void stack_push(queue<int>& q,int value){        //value 값을 q의 마지막에 푸시
    q.push(value);
}

void stack_pop(queue<int>& q){        //q의 마지막을 pop
    queue<int> q2;
    while(q.size()!=1){
        int x=q.front();
        q2.push(x);
        q.pop();
    }
    q.swap(q2);       // q2 복사
    q2.pop();           // 삭제할 원소 삭제
}


int main(){
    queue<int, list<int> > q; //q는 queue 이지만 작동방식이 list 처럼 필요한 기능(앞뒤에서의 삽입/삭제)만 빌려 쓰는 것입니다

    // 

    q.push(10);
    q.push(20);
    q.push(30);


    queue<int> q2;
    q2.push(10);
    q2.push(20);
    q2.push(30);
    stack_push(q2,40);

    while( !q2.empty() )
    {
        cout << q2.front() << endl;
        q2.pop();
    }

    cout<<endl;
    queue<int> q3;
    q3.push(10);
    q3.push(20);
    q3.push(30);
    stack_pop(q3);          // queue 에서 stack 처럼 구현하는 pop 함수

    while( !q3.empty() )
    {
        cout << q3.front() << endl;
        q3.pop();
    }

    cout<<endl;
    while( !q.empty() )
    {
        cout << q.front() << endl;
        q.pop();
    }
    return 0;
}