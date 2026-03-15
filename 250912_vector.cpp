#include <iostream>
#include <vector>    // vector 클래스 사용하고자 할때 
#include <algorithm>    // 알고리즘 함수 사용시
#include <map>          // 맵 사용시 필요한 헤더파일
using namespace std;


vector<int> sum(vector<int>& nums,int size){                   // nums라는 외부에 있는 정수형을 저장하는 벡터를 직접 참조하여 매개변수로 사용하고  
    int sums=0;
    for (int i=0;i<size;i++){
        sums+=nums[i];
    }
    return {size,sums};                                                               // 리턴을 벡터형태로 하겠다

}



// 결국 벡터 컨테이너는 크기를 지정할 필요 없이 크기가 유동적인 배열이라고 보면됨
// 배열과 같은 구조를 띄기에 원소에 접근할때 인덱스 사용
// 참조한다는건 값을 복사하는게 아니라 그 객체나 변수의 원본에 대한 별명을 칭한다고 생각하면됨
// 참조는 수정가능 유무로 인해 이용된다 일반적으로는 값을 복사해서 전달하기에
// 배열과는 다른점은 인덱스로 접근해서 값을 변경할수도 있지만
// v.at(2)=5 처럼 at 함수 사용하기도 한다





int main(){
    vector<int> v;      // 벡터 객체를 사용할것이고 int형태의 자료를 저장할것이다   at()   push_back() 
    v.push_back(1);    // vector의 맨 마지막에 1을 삽입하겠다
    v.push_back(2); 
    v.push_back(3);
    v.at(2)=5;          // v의 3번째 원소값을 5로 변경          
    for(int i=0;i<3;i++)
        cout<<v[i]<<endl;   // 1 2 5 출력



    vector<int>::iterator it;       // it은 int타입 벡터의 원소에대한 포인터(원소들을 가리키는 주소?)
    it=v.begin();               // 벡터의 첫부분을 가리키도록 초기화        v.end()는 마지막 다음 자리에 대한 주소
    it++;               // 다음주소
    int n=*it;          //it에 저장된 값을 n에      1 2 5 중에서 2를 가리킴
    cout<<n<<endl;

    it=v.erase(it);      // it가 가리키고 있던곳에 있는 원소를 제거하고 그 다음 원소를 it이 가르키라고 하라는 말    1 5 가 되어있음
    for(int i=0;i<2;i++)
        cout<<v[i]<<endl;       // 1 5 출력
    it=v.end();                 // 5 다음공간을 가리키게됨

    for (it = v.begin(); it != v.end(); it++)
    {                // iterator를 이용하여 모든 원소 탐색
        int n = *it; // it가 가리키는 원소 값 리턴
        n = n * 2;   // 곱하기 2
        *it = n;     // it가 가리키는 원소에 값 쓰기
    }

    // 이런식으로 포인터에 대해서 *연산자 사용해서 값에 접근 가능

    vector<int> a;
    a.push_back(1);
    a.push_back(2);
    a.push_back(3);
    for(int i=0;i<3;i++){
        cout<<a[i];
    }
    cout<<endl;
    a=sum(a,3);                 //sum(a,3)의 리턴형태는 벡터이다            {3,6} 이라는 벡터가 a에 저장
    for(int i=0;i<2;i++){
        cout<<a[i];
    }
    cout<<endl;



    map<string,int> number;                 // 키는 문자열, 값은 정수형태인 맵을 정의
    number["one"]=1;
    number.insert(make_pair("two",2));          // 맵에 추가하는 방법 두가지
    int k=number.size();                        // 맵에 있는 쌍들의 개수 리턴
    cout<<k<<endl;

    

    
}
