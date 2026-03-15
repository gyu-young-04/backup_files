#include <iostream>
#include <queue>
#include <deque>
using namespace std;

int main()
{
    priority_queue<int> pq1; // 기본컨테이너 vector<int>, 기본적으로 큰값이 우선순위가 높다
    pq1.push(40);
    pq1.push(20);
    pq1.push(30);
    pq1.push(50);
    pq1.push(10);

    cout << "priority_queue[less]:" << endl;
    while (!pq1.empty())
    {
        cout << pq1.top() << endl;
        pq1.pop();
    }
    cout << "================" << endl;

    priority_queue<int, deque<int>, greater<int>> pq2;      // deque의 컨테이너 방식으로 실행되고(딱히 이점은 없음 그냥 vector 쓰자)
                                                            // 작은값이 우선순위가 높게 설정가능( 점점 커진다는 의미의 greater)
    pq2.push(40);
    pq2.push(20);
    pq2.push(30);
    pq2.push(50);
    pq2.push(10);

    cout << "priority_queue[greater]:" << endl;
    while (!pq2.empty())
    {
        cout << pq2.top() << endl;
        pq2.pop();
    }
}