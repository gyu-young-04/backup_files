#include <iostream>
#include <map>          // map 컨테이너를 사용하겠다
#include <string>
using namespace std;




// 맵 컨테이너의 경우 쌍의 자료를 활용할때 사용한다(사전 구조)







int main(){ 
    map<string,string> dic;     // 키와 값 모두 문자열을 가지는 map 형성
    dic.insert(make_pair("love","사랑"));      // 원소 저장 방법1
    dic["happy"]="행복";                        // 원소 저장 방법2
    string kor = dic["love"];          // kor 에 "사랑" 저장
    dic["phone"]="휴대전화";


    cout << "저장된 단어 개수 " << dic.size() << endl;         // map에 저장된 단어 수 - 3개   dic.size()로 맵 크기 리턴

    
    while(true){
        string eng;     // eng 이라는 문자열을 저장할 스트링 생성
        getline(cin,eng);   // 사용자로부터 문자열 받기
        if(eng=="exit")
            break;
        else if(dic.find(eng)==dic.end()){
            cout<<"없음"<<endl;
        }
        else {
            cout<<dic[eng]<<endl;
        }
    }

    cout<<"종료합니다"<<endl;


    






}