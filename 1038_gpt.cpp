#include <iostream>
#include <vector>               // vector 사용하겠다는 헤더파일
#include <algorithm>
using namespace std;

vector<long long> v;            // 벡터 선언

void dfs(long long num, int last_digit) {
    v.push_back(num);
    for (int i = 0; i < last_digit; i++) {
        dfs(num * 10 + i, i);
    }
}

//0 
// 1 10 
// 2 20         21 210 
// 3 30         31 32 310 320 321 3210
int main() {
    int N;
    cin >> N;

    // 감소하는 수 생성
    for (int i = 0; i < 10; i++) {          
        dfs(i, i);
    }

    sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());           // unique 로 중복을 없애고 빈 공간을 없앤다

    if (N >= v.size()) cout << -1 << "\n";
    else cout << v[N] << "\n";
    for(int i=0;i<100;i++){
        cout<<v[i]<<endl;
    }

    return 0;
}