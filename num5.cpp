#include <iostream>
#include <list>
using namespace std;


int main(){

    list<int> lt;       // 이중연결 리스트 구조로 구현되어있음 각각의 요소들은 이전 요소와 다음요소의 포인터를 저장하고있음

    // 리스트는 메모리가 연결된것이 아니기에 삽입삭제가 시간복잡도가 매우 작다 ( vector<int,list<int>> v 로 사용하는 이유)
    // 대신에 요소에 접근할때는 시작지점부터 차례로 찾아가는것이기에 시간복잡도가 n으로 다른것들에 비해 크다
    // 기본적으로 인덱스로 접근이 불가능하고 iterator 사용해야한다

}