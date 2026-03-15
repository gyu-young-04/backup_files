#include <iostream>
#include <string>
#include <vector>
#include <set>
using namespace std;

// kmp 실패 함수를 이용해야한다
// 문자열의 접두 접미를 조사하는 과정이 발상적으로 생각하기 어려운 방법
// 후..

int main(){
    string s;
    cin>>s;       // 
    vector<int> count(s.size()+1,0);      // 숫자의 출현 횟수 저장
    vector<int> v(s.size());        // 해당인덱스까지의 문자열에서 접두사와 접미사가 일치하는 개수 저장
    int length=0;
    int n=0;      // 문자열 길이의 최대를 저장
    v[0]=length;
    for(int i=1;i<s.size();i++){            // ABABCABAB  001201234
        if(s[length]==s[i]){
            length++;
            v[i]=length;
        }
        else{                   // 불일치 발생시 length 조절
            while(true){
                if(length==0){
                    v[i]=length;
                    break;
                }
                else {
                    length=v[length-1];
                }
                if(s[length]==s[i]){
                    length++;
                    v[i]=length;
                    break;
                }
            }
        }
    }
    for (int i = 0; i < s.size() - 1; ++i) {
        // lps[i]가 0인 경우도 포함 (빈 문자열이 아닌, 길이 0인 패턴)
        count[v[i]]++; 
    }
    int current_len=v[s.size()-1];
    while (current_len != 0) {
        if (count[current_len] >= 1) {
            // 발견! 이 길이가 가장 긴 길이다.
            cout << s.substr(0, current_len) << "\n";
            return 0;
        }
        // 중간에 나타나지 않았다면, KMP 링크를 따라 다음으로 긴 접두사/접미사로 이동
        current_len = v[current_len - 1];
    }
    // 모든 가능한 길이를 시도했지만, 중간에 나타나는 경우가 없었음
    cout << -1 << "\n";
}