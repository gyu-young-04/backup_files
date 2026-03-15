#include <iostream>
#include <vector>
#include <string>
using namespace std;

// 단순히 insert 사용하면 시간복잡도가 커진다 (불균형 트리의 경우(최악))

// 수열의 크기가 최대 300000 이기에 트리를 직접 구현하면 복잡하다 -> 새로운 방법이 필요

// set(레드블랙트리가 구현되어있음)(균형이진트리) 사용하면 간단 - 트리가 한쪽으로 치우쳐져있지 않도록 자동조정 - 그럼 높이값 달라지는거 아닌가?

// 해답 - set의 내부구조에서의 깊이는 편항트리의 깊이와 차이가 발생할지라도 문제에서 요구하듯이 깊이만 추출할것이기에
//        결국 부모노드가 뭔지 찾고 그 노드에서 깊이를 1 증가시키면 자식노드의 깊이가 추출되는것이기에
//        내부구조의 트리의 깊이와는 무관
//        결국 빠르게 트리에 추가하고 싶은것이기에 편향트리적으로 접근하지않고 균형이진트리로 접근


int c=0;
class Node{
    public:
        int data;
        Node* left,*right;
        Node(int d){
            data=d;
            left=nullptr;
            right=nullptr;
        }
};

void insert(int x,Node* node){
    c++;
    if(node->data>x){
        if(node->left==nullptr){
            Node* a=new Node(x);
            node->left=a;
        }
        else    
            insert(x,node->left);
    }
    else if(node->data<x){
        if(node->right==nullptr){
            Node* a=new Node(x);
            node->right=a;
        }

        else    
            insert(x,node->right);
    }
}


int main(){
    int N;
    cin>>N;
    int root;
    cin>>root;
    int d;
    vector<int> v;
    v.push_back(c);
    Node* a=new Node(root); // 루트노드는 따로 생성
    for(int i=1;i<N;i++){
        cin>>d;
        insert(d,a);
        v.push_back(c);
    }
    for(int i=0;i<N;i++){
        cout<<v[i]<<"\n";
    }
}