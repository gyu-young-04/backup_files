#include <iostream>
#include <deque>
using namespace std;

int main()
{
    deque<int> dq;      // front back 에서 삽입 삭제 모두 가능 (pop , push)         덱

    for(int i = 0 ; i < 10 ; i++)       // 10 20 30 ... 100
        dq.push_back( (i+1)*10 );

    deque<int>::iterator iter;
    deque<int>::iterator iter2;
    for(iter = dq.begin(); iter != dq.end(); ++iter)
        cout << *iter << ' ';
    cout << endl;

    iter = dq.begin()+2;
    iter2 = dq.insert( iter , 500);     // 원하는 위치에 삽입 (iterator 사용) 하고 위치를 반환
    cout << *iter2 << endl;

    for(iter = dq.begin(); iter != dq.end(); ++iter)
        cout << *iter << ' ';
    cout << endl;

    for(deque<int>::size_type i = 0 ; i < dq.size();i++){
        cout<<dq[i]<<" ";
    }
    cout << endl;

    while(!dq.empty()){
        cout<<dq.front()<<" ";
        dq.pop_front();
    }

    return 0;
}

