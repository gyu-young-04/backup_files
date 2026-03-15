#include <iostream>
#include <vector>
#include <map>
#include <string>
using namespace std;

// step 1 - postorder의 마지막 원소인 루트를 정답에 저장
// step 2 - inorder에서 루트의 위치를 찾아서 그 이전 left의 원소의 개수를 저장
// step 3 - postorder에서 위 개수만큼 앞에서 추출해서 마지막 원소를 루트에 저장

// 인덱스를 초과 하거나 범위가 맞지 않으면 시간초과나 메모리 초과가 발생한다 - 주의깊게 설정하는것이 중요

vector<int> answer;
int N;
map<int,int> mp;   // 숫자 - 인덱스 inorder의 숫자정보들 저장할것임


void preorder(vector<int>& in,vector<int>& post,int size,int start_in,int start_post){  
    if(size==0)
        return;
     // in이랑 post 받아서 루트 정답벡터에 저장하고 새롭게 나눈 것들 또한 재귀적으로 실행
    if(size==1){    // 1개일때
        answer.push_back(in[start_in]);
        return;
    }     
    int root=post[start_post+size-1]; // 마지막 원소 - 루트
    answer.push_back(root);
    int a=mp[root];     // a는 루트의 인덱스
    int leftSize = a - start_in;
    int rightSize=size-1-leftSize;
    // inorder에서 root의 위치가 궁금함

    preorder(in,post,leftSize,start_in, start_post);
    preorder(in,post,rightSize,a + 1, start_post + leftSize);
}

int main(){
    int n;
    cin>>N;
    vector<int> in;
    vector<int> post;
    for(int i=0;i<N;i++){
        cin>>n;
        in.push_back(n);
        mp[n]=i;
    }
    for(int i=0;i<N;i++){
        cin>>n;
        post.push_back(n);
    }
    preorder(in,post,N,0,0);
    for(int i=0;i<answer.size();i++){
        cout<<answer[i]<<" ";
    }
}