#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>    
using namespace std;

// 2차원 배열이 주어진다고 해서 굳이 이차원 벡터로 탐색할 필요는 없다 
// string 형태로 만들고 변화를 주면 간단한 시간복잡도로 해결가능

int main() {
    string start = "";     
    int x;

    for (int i = 0; i < 9; i++) {
        cin >> x;
        start += char(x + '0');     // 숫자를 입력받아서 string 형태로 첨가
    }

    queue<string> q;
    unordered_map<string, int> dist;            // map 은 key가 자동으로 정렬이 되기에 시간복잡도가 크다

    q.push(start);
    dist[start] = 0;

    string goal = "123456780";

    int dx[4] = {1, -1, 0, 0};      // 상하좌우 이동시에 주로 사용하는 배열
    int dy[4] = {0, 0, 1, -1};

    while (!q.empty()) {
        string cur = q.front();
        q.pop();

        if (cur == goal) {
            cout << dist[cur];
            return 0;
        }

        int z = cur.find('0');      // string 사용시에 이렇게 0을 찾을때 간단해진다
        int x0 = z / 3;
        int y0 = z % 3;

        for (int k = 0; k < 4; k++) {
            int nx = x0 + dx[k];
            int ny = y0 + dy[k];

            if (nx < 0 || nx >= 3 || ny < 0 || ny >= 3) continue;

            string nxt = cur;
            swap(nxt[x0 * 3 + y0], nxt[nx * 3 + ny]);       // 간단히 swap을 사용해서 바꾸기 가능

            if (!dist.count(nxt)) {     // 맵에 nxt라는 문자열의 키가 있는지 (다시말해 방문한적 있는지) 
                dist[nxt] = dist[cur] + 1;
                q.push(nxt);
            }
        }
    }

    cout << -1;
}