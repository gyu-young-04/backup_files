#include <iostream>
#include <string>
using namespace std;


// 배열로 이진트리 구현하기 

// 모든 이진트리를 포화 이진트리로 가정 (모든레벨에 노드가 전부 있는)
// 노드에 번호를 붙여서 배열의 인덱스처럼
// 0번 인덱스는 null 유지
// 노드i의 부모 노드 인덱스 = i/2   (소수점 버림 자동)
//  왼쪽 자식노드 인덱스 = 2i
// 오른쪽 자식노드 인덱스 = 2i+1


class Node{ // 부모자식 노드의 인덱스만을 저장
    int i;
    int parent=i/2;
    int left=2*i;
    int right=2*i+1;
};
int main(){         // 트리를 배열로 받는다(vector<int>로) 그리고 인덱스로 접근해서 순회


}