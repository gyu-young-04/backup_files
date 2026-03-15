#include <iostream>
#include <string>
#include <vector>
using namespace std;


// 8 3 2 1 5 7 이라고 가정

// 3 8 2 1 5 7
void insertion_sort(int* A,int n){      // 일단 숫자로 한정시키고 
    int j;
    for(int i=1;i<n;i++){               // key값 - A[i] 
        j=i-1;                      // 비교하는 값 - A[j]
        int key=A[i];
        while(j>=0 && key<A[j]){         // 자리찾아가는 과정
            A[j+1]=A[j];                // 8 8 2 1 5 7
            A[j]=key;
            j--;
        }
    }
    for(int i=0;i<n;i++){           
        cout<<A[i]<<" ";
    }
}

vector<vector<int>> vector_array(int **arr,int r,int c){ // arr[r][c]        // 2차원 배열을 vector로 변경하는 법

    // arr 에는 주소를 저장하는 배열의 첫번째 주소가 담겨있다


    vector<vector<int>> M(r,vector<int>(c));      // 전체 큰 벡터 설정
    // M은 포인터 변수가 아니기에 벡터 그자체를 가리킨다
    // 이렇게 하는게 편하다 그리고 공간이 만들어진다
    // M은 정수형 벡터를 원소로 가지는 벡터로서 
    // r의 크기를 가지고 그 안에 존재하는 원소는 c의 크기를 가지는 정수형 벡터라는 뜻
    //vector<vector<int>> M(r, vector<int>(c)); 
    //이 문장을 사용하여 R행 C열 크기의 2차원 벡터 M을 단 한 줄로 생성하고 
    //모든 요소를 0으로 초기화 -> 이는 동적 배열에서 new를 여러 번 호출하고 일일이 초기화하는 과정보다 간단
    
    for(int i=0;i<r;i++){
        for(int j=0;j<c;j++){
            M[i][j]=arr[i][j];
            cout<<M[i][j]<<" ";
        }
    }
    return M;
}

void vector_1(){
     int r=3,c=5;
    int k=0;
    int **arr=new int*[r];      // 3의 크기를 가지는 주소를 저장하는 공간 동적할당
    for(int i=0;i<r;i++){
        arr[i] = new int [c];       // 5의 크기를 가지는 정수를 저장하는 공간 동적할당
    }
    for(int i=0;i<r;i++){
        for(int j=0;j<c;j++){
            arr[i][j]=k;
            k++;
        }
    }
    vector<vector<int>> v;
    v=vector_array(arr,r,c);
    for(int i=0;i<r;i++){
        delete [] arr[i];           // 2차원 배열 1차원으로 만들기 - 반환
    }
    delete [] arr;      // 초기 전체 배열 반환
}

// 이중연결리스트를 만들기 위해서는 일단 노드 클래스 필요 그리고 이중연결리스트 클래스 필요


class Node{     // 노드 설정 (이중연결이기에 이전과 다음 노드를 나타낼수있어야한다)
    string data;
    Node* pre;
    Node* next;
    friend class doublelist;
    public:
        Node(string a=""){      // 여기서 이중연결 리스트 class 의 필요성이 느껴진다 이전 이후를 처리하기 번거롭기때문에
        this->data=a;
        }
        Node* get_juso(){return this;}
    


};

class doublelist{       // 멤버로 헤드와 꼬리가 필요        트리는 루트만 필요하기에 추가클래스 불필요
     Node* head;
     Node* tail;
     friend class Node;     // 친구등록으로 Node 클래스와 원활한 소통가능
     public:
        doublelist(){
            // 새로 노드두개를 만들어서 그 노드가 서로 head이며 tail 이다 라고 표현하자
            head=new Node;      // 동적할당
            tail=new Node;
            head->next=tail;    // friend 등록해야 사용가능
            tail->pre=head;
        }
        ~doublelist(){
            while (!empty())
                remove_node(head->next); // remove all but sentinels
            delete head;     // remove the sentinels
            delete tail;
        }
        
        bool empty(){
            if(head->next==tail)
                return true;
            else return false;
        }
        void front_push(string k){      // 헤드쪽에 노드 추가
            Node* a=new Node(k);   // 새로운 노드 생성시 주로 사용하는 방법
            a->next=head->next;
            head->next->pre=a;
            head->next = a;
            a->pre=head;
        }
        void back_push(string k){      // 꼬리쪽에 노드 추가
            Node* a=new Node(k);   // 새로운 노드 생성시 주로 사용하는 방법
            tail->pre->next = a;
            a->pre=tail->pre;
            tail->pre=a;
            a->next=tail;

        }
        void insert_push(Node* p,Node *e){       // p 다음자리에 e노드 끼우기
            e->next=p->next;
            p->next->pre=e;
            p->next=e;
            e->pre=p;
        }
        
        void remove_node(Node *e){      // 제거하려는 노드 주소받기
            e->next->pre=e->pre;
            e->pre->next=e->next;
            delete e;               // e는 생성될때 동적으로 할당받았을거이기에 반환필요
        }
    




};

// 8 
string reverse_string(string s){            //s를 입력받아서 반전된 문자열 리턴
    int l=s.length();
    if(l<=1)
        return s;       // 문자열 부분 추출
    else{
        string s2=s.substr(1, l - 2);
        return s[l-1]+reverse_string(s2)+s[0];
    }

}

int list_sum(vector<int> &arr,int index){
    if(index==arr.size()-1)
        return arr[index];
    else{
        return arr[index] + list_sum(arr,index+1);
    }
}


int main(){
    int a[6]={8,3,2,1,5,7};
    insertion_sort(a,sizeof(a)/sizeof(a[0]));
    cout<<endl;
    string s=reverse_string("happy");
    cout<<s<<endl;
    vector<int> v;
    vector<int> my_vector = {10, 20, 30, 40};
    v.push_back(1);
    v.push_back(2);
    v.push_back(3);
    v.push_back(4);
    cout<<list_sum(v,0)<<endl;    // 0번째 인덱스부터 끝까지 더함
    cout<<list_sum(my_vector,0)<<endl;

}