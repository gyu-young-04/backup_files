#include <iostream>
#include <list>
using namespace std;

int main()
{
    list<int> lt;

    lt.push_back(10);
    lt.push_back(20);
    lt.push_back(30);
    lt.push_back(10);
    lt.push_back(40);
    lt.push_back(50);
    lt.push_back(10);
    lt.push_back(10);
    
    list<int>::iterator iter;    
    for(iter = lt.begin(); iter != lt.end(); ++iter)
        cout << *iter << ' ';
    cout << endl;

    lt.remove(10); // 10 원소 모두 제거
    for(iter = lt.begin(); iter != lt.end(); ++iter)
        cout << *iter << ' ';
    cout << endl;
    list<int> lt2;
    lt2.push_front(10);
    lt2.push_front(10);
    lt2.push_front(50);
    lt2.push_front(40);
    lt2.push_front(10);
    lt2.push_front(30);
    lt2.push_front(20);
    lt2.push_front(10);
    list<int>::iterator iter2;    
    for(iter2 = lt2.begin(); iter2 != lt2.end(); ++iter2)
        cout << *iter2 << ' ';
    cout << endl;

    lt2.unique();       // 인접한 중복된 원소 제거
    for(iter2 = lt2.begin(); iter2 != lt2.end(); ++iter2)
        cout << *iter2 << ' ';
    cout << endl;

    // remove(10) - list에 있는 10을 모두 제거

    return 0;
}
