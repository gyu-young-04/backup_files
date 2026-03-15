#include <iostream>
#include <string>
#include <stack>
#include <queue>
#include <deque>
#include <list>
using namespace std;


// 


int main(){

    stack<int> s;       // 제일 상단만 접근
    s.push(10);
    s.push(20);
    s.push(30);
    cout<<s.top()<<endl;    // 30

    queue<int> q1;
    
    queue<int,list<int>> q2;       // front rear 한정접근
    // list를 사용하는 queue
    // queue 이지만 작동 매커니즘 (push_back)처럼 list 의 방식을 따르게 된다는 뜻

    deque<int> d;       // 앞뒤에 push pop 모두 가능

}