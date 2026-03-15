#include <iostream>
#include <string>
#include <queue>        // 먼저들어온게 먼저나감
#include <list>         // 메모리가 붙어있는게 아닌 iterator로 연결 (포인터)
#include <deque>        // 앞뒤 모두 삽입삭제가능
#include <algorithm>
#include <cmath>
#include <stack>
using namespace std;


// 이진트리 연결리스트와 배열 각각으로 구현해보기 

// 1.연결리스트로 구현하기
// 일단 노드 클래스 필요


class Node {
    public:
        int data;
        Node* parent;
        Node* child1;        
        Node* child2;
        Node(int d=0){    // 노드 생성 (아직 부모와 자식 뭔지 모름)
            this->data=d;
        }
        Node* juso(){
            return this;
        }
        bool isleaf(Node*a){        // 노드가 단말노드인가
            if(a->child1==NULL &&a->child2==NULL)
                return true;
            else false;
        }


    // 클래스 전체에 통용되게 선언하는 변수?    static

};  

int get_tree_height(Node* r){           // 트리의 루트노드를 받아와서 트리의 높이계산
            if(r==NULL)
                return 0;
            if(r->child1 ==NULL)
                return 1+get_tree_height(r->child2);
            if(r->child2 ==NULL)
                return 1+get_tree_height(r->child1);
             return 1+max(get_tree_height(r->child2),get_tree_height(r->child1));   
}


int count_node(Node* a){        // 루트노드를 받아서 노드개수측정
    if(a==NULL)
        return 0;
    return 1+count_node(a->child1) +count_node(a->child2);
}

bool check_full_tree(Node* a){              // 루트의 주소를 받아서 포화 이진트리인지 체크
    int n=count_node(a);
    int h=get_tree_height(a);
    if(n==pow(2,h)-1)
        return true;
    else return false;
    
}
// 포화 이진 트리인지 체크하는 함수 - 레벨 모두 노드가 꽉 차있는 이진트리
// 완전 이진 트리인지 체크하는 함수 - 가장 마지막레벨에 순서대로 저장된 경우


bool check_complete_tree(Node* a){  // 완전 이진 트리인지 체크 bfs로        // 처음 빈공간을 발견한 이후 덱에있는 부모들 조사할때 전부 자식이 비어있어야한다
    deque<Node*> d;
    d.push_front(a);
    bool answer=false;      //NULL 을 발견했는지 체크하는
    Node* k=d.front();                  //     0
    while(!d.empty()){          // 한번의 탐색으로 체크가능
        k=d.front();
        if(k->child1==NULL){            // 빈공간 발견했음을 표시
            answer=true;
        }
        else{                       
            if(answer==true){       // 비어있지 않은데 빈공간을 이전에 발견했다면
                return false;
            }
            d.push_back(k->child1);
        }
        if(k->child2==NULL){
            answer=true;
        }
        else{
            if(answer==true){       // 비어있지 않은데 빈공간을 이전에 발견했다면
                return false;
            }
            d.push_back(k->child2);
        }
        d.pop_front();

    }
    return answer;

}

void dfs(Node *a){     // tree dfs 방식 순회        a라는 루트로부터 재귀함수로 순회할것
    if (a == NULL) return;
    if(a->child1!=NULL)
        dfs(a->child1);
    if(a->child2!=NULL)
        dfs(a->child2);    
}

void stack_dfs(Node* a){    // 왼쪽 자식노드를 나중에 넣어야함      dfs - 재귀 , 반복(stack)    bfs - queue,deque 로 구현
    stack<Node*> s;
    s.push(a);
    while(!s.empty()){          //   3 
        Node* k =s.top();
        s.pop();
        if (k->child2 != NULL) {
            s.push(k->child2);
        }

        // 🌟 3. 왼쪽 자식 나중에 체크 후 스택에 넣기 (왼쪽이 먼저 꺼내지도록)  // NULL 체크 항상 조심
        if (k->child1 != NULL) {
            s.push(k->child1);
        }
    }
}

// 순서만 바꾸면 중위순회 후위순회 모두 구현 가능

Node* bfs(Node *a){     // bfs에서 빈 공간이 존재하는 부모노드 찾기    
    deque<Node*> d;     // 탐색할 주소들을 저장할 덱 설정
    d.push_back(a);                 //
    Node*k;
    while(!d.empty()){
        k =d.front();
        d.pop_front();
        cout<<k->data<<" ";
        if(k->child1==NULL)
            return k;
        else d.push_back(k->child1);

        if(k->child2==NULL)
            return k;
        else d.push_back(k->child2);
    }
    return k;
}

Node* make_tree(vector<int> v){          // 숫자 n개를 입력받아서 완전이진트리로 만드는 코드(루트 노드의 주소를 반환)   bfs 방식
    deque<Node*> d;         // 결국 노드를 새로 만들어야하기에 동적할당필요 ,, 만들어져있는 트리를 검사하는게 아니기에
    Node* k=new Node(v[0]);     // 루트 노드 생성
    d.push_front(k);        // 이건 만들어진 트리를 탐색하는게 아니기에 while 이 아닌 for 사용해서 노드생성

    for(int i=1;i<v.size();i++){
        Node* p=d.front();          // 부모노드 결정        //   

        Node* n=new Node(v[i]);

        if(p->child1==NULL){
            d.push_back(n);
            p->child1=n;
            n->parent=p;
        }
        else if(p->child2==NULL){
            p->child2=n;
            n->parent=p;
            d.pop_front();
            d.push_back(n);   
        }
    }
    return k;

}

// 배열을 원형화해서 queue 구현 가능

// 트리구조를 탐색할때 노드를 동적생성할필요 없다
// 트리를 만들때는 필요로 하다



int main(){


}