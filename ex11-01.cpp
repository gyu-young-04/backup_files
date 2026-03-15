#include <iostream>
#include <stack>
#include <vector>
using namespace std;

void erase_all(stack<int,vector<int>>& s){ // s는 스택인데 int형을 저장하고 내부적으로는 vector의 방식이 구현되었다는 뜻
    if(s.empty()){
        return;
    }
    s.pop();
    erase_all(s);
}

// stack 이랑 queue 만 컨테이너 어뎁터 
// 작동방식 변경 가능            queue<int,list<int>> q;  를 사용할때의 이점


int main()
{
    stack<int> st;

    st.push(10);
    st.push(20);
    st.push(30);

    while( !st.empty() )
    {
        cout << st.top() << endl;
        st.pop();
    }
    vector<int> v = {1,2,3,4,5};
    stack<int,vector<int>> mystack(v);      // 벡터를 내부 저장소로 사용하여 스택의 기능을 구현하는 것입니다.
    // 기본적으로 기능이 바뀌는게 아니라 push 나 pop 의 구현방법이 바뀌게 되는것 
    erase_all(mystack);
    return 0;
}