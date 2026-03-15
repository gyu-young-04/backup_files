#include <iostream>
#include <vector>
using namespace std;

const int MAX = 1001; 
vector<int> graph[MAX]; // 인접 리스트      간선을 표시하기 위해 간선 양옆의 노드들의 관계를 저장할 2차원 배열과도 유사한 배열
bool visited[MAX];      // 방문 여부

void dfs(int node) {
    visited[node] = true;
    cout << node << " "; // 탐색 순서 출력 (확인용)

    for (int next : graph[node]) {  // dfs(1) 실행시 graph[1]={2,3}  next=2 -> next=3
        if (!visited[next]) {
            dfs(next);
        }
    }
}

// n=2 n=3
//n=2 일때 n=4 n=5
// n=4 일때 방문. (불가) 따라서 위에 n=5 방문. 또 (불가)
// 따라서 n=3 방문  n=6  , n=7
// n=6 방문 . 3은 이미 방문했기에 (불가) n=7 방문 3은 이미 방문했기에 불가 
// END

// 재귀함수 사용시에 중간에 다시 함수를 불러온다 하더라도 이전에 실행되지 않은 부분들은 중간의 함수가 다 실행되면 이어서 실행되기에 dfs구현시에 유용

// 1 2 4 5 3 6 7

int main() {
    int n, m; // 정점 개수, 간선 개수
    cin >> n >> m;

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        graph[u].push_back(v);
        graph[v].push_back(u); // 무방향 그래프일 경우
    }
    dfs(1); // 1번 노드부터 시작
}
// n=7 , m=6 일때 
//간선 표현
// 1 - 2
// 1 - 3
// 2 - 4
// 2 - 5
// 3 - 6
// 3 - 7

// 이렇게 적는다면
// graph[1]={2,3}           cout<<graph[1]<<endl; 사용 불가 graph의 데이터들은 vector 이기에 하나하나 출력해줘야함
// graph[2]={1,4,5}
// graph[3]={1,6,7}
// graph[4]={2}
// graph[5]={2}
// graph[6]={3}
// graph[7]={3}

// 이런식으로 저장이 된다 (간선표시)


// vector<자료형> v(크기, 초기값); 이런식으로 선언한다면 v라는 벡터 1개가 선언이 된거지만
// vector<int> graph[MAX];  이런식으로 선언한다면 graph라는 MAX의 크기를 가진 배열 각각에 int 타입을 저장할수있는 벡터 1개씩 저장할수 있다는 뜻