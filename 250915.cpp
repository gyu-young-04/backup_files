#include <iostream>
#include <string>
using namespace std;
#define NUM 3


// 각각의 노드들 표현하기

// 뭔가 이상함

// 중지..

class Node{
    public: 
        int a[NUM][NUM];                // 생성하기 이전의 노드들의 정보를 받아와야하는데  
        int floor=1;
        Node *previous;                 // 이전 노드를 가리키는 포인터 설정
        void first_state(Node node);
        void next_node(Node node);
};


int answer[NUM][NUM]={1,2,3,4,5,6,7,8,0};

void first_state(Node node){
    node.a[0][0]=1;
    node.a[0][1]=2;
    node.a[0][2]=3;
    node.a[1][0]=0;
    node.a[1][1]=4;
    node.a[1][2]=6;
    node.a[2][0]=7;
    node.a[2][1]=5;
    node.a[2][2]=8;
}

void next_node(Node node);
void right_node(Node node);
void left_node(Node node);
void up_node(Node node);
void down_node(Node node);

void right_node(Node node){
    if(node.floor>2){
        next_node(*node.previous);
        return;
    }
    Node node_right;
    node_right.previous=&node;
    node_right.floor=node.floor+1;
    for (int i=0;i<NUM;i++){
        for (int j=0;j<NUM;j++){
            node_right.a[i][j]=node.a[i][j];
        }
    
    }
    int m=0;
    for (int i=0;i<NUM;i++){
        for (int j=0;j<NUM;j++){
            if(node.a[i][j]==0){
                node_right.a[i][j]=node.a[i][j+1];
                node_right.a[i][j+1]=0;
            }
            if(answer[i][j]!=node_right.a[i][j]){
                m=1;
            }
        }
    }
    if (m==0){
        cout<<"오른쪽 노드에서 정답 발견"<<endl;
        return;
    }
    cout<<"오른쪽 노드 생성"<<endl;
    next_node(node_right);

}
void left_node(Node node){
    if(node.floor>2){
        next_node(*node.previous);
        return;
    }
    Node node_left;
    node_left.previous=&node;
    node_left.floor=node.floor+1;
    for (int i=0;i<NUM;i++){
        for (int j=0;j<NUM;j++){
            node_left.a[i][j]=node.a[i][j];
        }
    }
    int m=0;
    for (int i=0;i<NUM;i++){
        for (int j=0;j<NUM;j++){
            if(node.a[i][j]==0){
                node_left.a[i][j]=node.a[i][j-1];
                node_left.a[i][j-1]=0;
            }
            if(answer[i][j]!=node_left.a[i][j]){
                m=1;
            }
        }
    }
    if (m==0){
        cout<<"왼쪽 노드에서 정답 발견"<<endl;
        return;
    }

    cout<<"왼쪽 노드 생성"<<endl;
    next_node(node_left);
}

void up_node(Node node){
    if(node.floor>2){
        next_node(*node.previous);
        return;
    }
    Node node_up;
    node_up.previous=&node;
    node_up.floor=node.floor+1;
    for (int i=0;i<NUM;i++){
        for (int j=0;j<NUM;j++){
            node_up.a[i][j]=node.a[i][j];
        }
    }
    int m=0;
    for (int i=0;i<NUM;i++){
        for (int j=0;j<NUM;j++){
            if(node.a[i][j]==0){
                node_up.a[i][j]=node.a[i-1][j];
                node_up.a[i-1][j]=0;
            }
            if(answer[i][j]!=node_up.a[i][j]){
                m=1;
            }
        }
    }
    if (m==0){
        cout<<"위쪽 노드에서 정답 발견"<<endl;
        return;
    }
    cout<<"위쪽 노드 생성"<<endl;
    next_node(node_up);
}

void down_node(Node node){
    if(node.floor>2){
        cout<<"2층에서는 찾을수 없었습니다"<<endl;
        return;
    }
    Node node_down;
    node_down.previous=&node;
    node_down.floor=node.floor+1;
    for (int i=0;i<NUM;i++){
        for (int j=0;j<NUM;j++){
            node_down.a[i][j]=node.a[i][j];
        }
    }
    int m=0;
    for (int i=0;i<NUM;i++){
        for (int j=0;j<NUM;j++){
            if(node.a[i][j]==0){
                node_down.a[i][j]=node.a[i+1][j];
                node_down.a[i+1][j]=0;
            }
            if(answer[i][j]!=node_down.a[i][j]){
                m=1;
            }
    
        }
    }
     if (m==0){
        cout<<"아래쪽 노드에서 정답 발견"<<endl;
        return;
    }
    cout<<"아래쪽 노드 생성"<<endl;
    next_node(node_down);
}

void next_node(Node node){
    if((node.a[0][2]!=0 &&node.a[1][2]!=0) &&(node.a[1][2]!=0 && node.a[2][2]!=0 ));
        right_node(node);
    if((node.a[0][0]!=0 &&node.a[1][0]!=0) &&(node.a[1][0]!=0 && node.a[2][0]!=0 ));
        left_node(node);
     if((node.a[0][1]!=0 &&node.a[0][0]!=0) &&(node.a[0][0]!=0 && node.a[0][2]!=0 ));
        up_node(node);
     if((node.a[2][0]!=0 &&node.a[2][1]!=0) &&(node.a[2][1]!=0 && node.a[2][2]!=0 ));
        down_node(node);
    
}


int main(){
    Node first;
    first_state(first);
    next_node(first);

}