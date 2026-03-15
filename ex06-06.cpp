#include <iostream>
#include <vector>
using namespace std;

int main(){ 
    vector<int> v1(5); //0���� �ʱ�ȭ�� size�� 5�� �����̳�         크기 지정 가능(메모리 공간 할당)
    //vector<int> v1(5,1);   5개 크기에 모두 1로 초기화
    vector<int> V{2,3,5,7};     // 벡터에 2,3,5,7 저장 (공간 4개)
    V.resize(10);      // 공간을 10개까지 할당 받고 나머지 6개의 공간은 0으로 초기화
    V.resize(15,6);     // 공간을 15개까지 할당 받고 11번째부터 15번째 공간은 6으로 초기화

    v1.push_back(10); //10 �߰�
    v1.push_back(20); //20 �߰�
    v1.push_back(30); //30 �߰�
    v1.push_back(40); //40 �߰�
    v1.push_back(50); //50 �߰�

    // 0 0 0 0 0 10 20 30 40 50

    // v1.pop_back();    // 마지막 항목 삭제
    for(vector<int>::size_type i = 0 ; i < v1.size() ; ++i)
        cout << v1[i] << " ";   
    cout << endl;
    // v1.front()=100;      // 제일 앞 100으로 변경

    vector<int> v2(5); //0���� �ʱ�ȭ�� size�� 5�� �����̳�
    v2[0] = 10; // 0���� 10�� ����
    v2[1] = 20; // 0���� 20�� ����
    v2[2] = 30; // 0���� 30�� ����
    v2[3] = 40; // 0���� 40�� ����
    v2[4] = 50; // 0���� 50�� ����
    
    for(vector<int>::size_type i = 0 ; i < v2.size() ; ++i)
        cout << v2[i] << " ";   
    cout << endl;

    cout<<v1.size()<<endl;
    cout<<v1.capacity()<<endl;

    // 10 10 

    cout<<v2.size()<<endl;
    cout<<v2.capacity()<<endl;

    // 5 5

    
    v2.resize(v1.size());       
    v2=v1;

    vector<int> v3(10);
    v3.insert(v3.end(),v2.begin(),v2.end());        //  v3의 끝에다가 v2의 시작부터 v2의 끝까지를 삽입

    for(vector<int>::size_type i = 0 ; i < v3.size() ; ++i)
        cout << v3[i] << " ";   
    cout << endl;


    for(vector<int>::size_type i = 0 ; i < v2.size() ; ++i)
        cout << v2[i] << " ";   
    cout << endl;

    return 0;

}