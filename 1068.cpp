#include <iostream>
using namespace std;

// 각 노드(객체)를 생성할때 이전 부모의 주소와 자식의 주소를 저장하면서 
// 트리를 생성하고 받은 숫자와 같은 노드가 발견되면 그 노드의 부모노드의 자식노드를 가리키는 주소를 nullptr로 만든다
// 그리고 자식노드가 없는 노드의 수를 센다

// 노드를 만들고 노드의 자식노드를 가리키는 주소를 비게 만드는게 나은가
// 노드를 만들면서 제거해야할 노드가 등장하면 없애고 만들어야 하는가 - 구현 발상 어렵다

class Node{
    public:
        int num;
        Node* parent;
        Node* child;
        bool check_leafnode(Node* node);        // true -  자식노드 없음
        void create_Node(int n);
        Node* return_juso(Node* node);






};

// 꼭 노드를 연결해야하는가
// 그냥 배열에 부모노드의 인덱스를 저장하기만 하고 
// 숫자 하나를 받아서 그 인덱스를 없애고 그 인덱스의 값을 가지는 인덱스를 또 없애고 또 없애고..


Node* return_juso(Node* node){
    return node;
}
void create_Node(Node* n){        // num 번째 노드, 부모 자식 노드를 설정하는 함수
    int r;
    cin>>r;             // r은 부모노드의 num
    Node *a;     // 노드 
    Node *b;     // 예비 노드 ( 부모노드와 자식노드를 연결시켜줄 중간노드 )
    a->child=b;
    if(r==-1){
        a->parent=nullptr;
        a->num=i;
        return;
    }
    else{           // r에는 부모의 num이 저장 
        // 부모노드를 num이 r인 노드랑 연결시키기

        a->parent=       // 부모노드 어케 연결시킴
        a->num=i;
        a->child=nullptr;

    }

}

bool check_leafnode(Node* node){
    if(node->child==nullptr)
        return  true;
    else return false;
}

int main(){
    int N;
    cin>>N;
    Node node;
    create_root(node);          // 트리의 루트를 만드는 함수
    create_tree(node);  // N개의 노드 만들기 (node 는 부모노드)
    
     




}