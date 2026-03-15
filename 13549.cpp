#include <iostream>
#include <vector>
#include <deque>
using namespace std;


// 노드자체를 시간의 짦음을 기준으로 방문하기에 BFS 라고 보는게 맞다
// 노드를 수의 관점에서 볼때는 DFS 인것처럼 보이기도 하다

// 5 17 일때 
void rail(){      // 가중치가 0인것을 앞에 삽입하고 차례차례 덱에 
    int N, K;
    cin >> N >> K;
    vector<int> dist(200001,200001);        // 각각의 위치에 대해 시작지점에서(N) 도달하는데 걸리는 시간 저장하는 벡터
    deque<int> dq;                          // 각각의 숫자를 저장하는데 두배하는 숫자는 앞으로 삽입(시간 0) 나머지는 뒤로 삽입(시간 1)

    dist[N]=0;          // 시작지점까지의 시간은 0이니
    dq.push_front(N);       // N에서부터 시작합니다


    while(!dq.empty()){             // 탐색

        int con = dq.front();       // con=N
        dq.pop_front();


        cout<<con<<endl;
        if(con>K)
            continue;
        if(con==K){                 // 가장짧은 시간을 먼저 탐색했기에 목적지에 도착했을때의 시간이 가장 짧은 시간이다
            cout<<dist[con]<<" "<<endl;
            return;
        }

        // con에서부터 2배, -1 , +1 을 수행할것

        // 5
        // 10 4 6
        // 20 4 6 9 11
        // 4 6 9 11
        // 8 6 9 11 3 5

        // 그 위치까지 더 빨리가는 시간이 있으면 그걸 계속 갱신할거야 라는 함수
        int num=con*2;
        if(dist[con]<dist[num]){    // 2배한 경우의 시간이 더 걸린다면 
            dist[num]=dist[con];
            dq.push_front(num);     // 
        }
        num=con-1;

        // 6  8
        // 5  4   현재까지 4까지 가는데에 걸리는 시간이 더 짧다면 
        if(num >= 0 &&dist[con]<dist[num]-1){    // 2배한 경우의 시간이 더 걸린다면 
            dist[num]=dist[con]+1;
            dq.push_back(num);     // 
        }

        // 6 8
        // 5 6
        num=con+1;
        if(dist[con]<dist[num]-1){    // 2배한 경우의 시간이 더 걸린다면 
            dist[num]=dist[con]+1;
            dq.push_back(num);     // 
        }
        // dq에 10 4 6 저장되고 dist[10]=0 dist[4]=1 dist[6]=1 저장됨
    }

                    // 5
                    // 10 4 6
                    // 20 9 11 8 3 5 12 5 7 저장 되면서 각각의 숫자에 대해 가중치를 더해준다
                    // 시간을 저장하는 배열 필요




}




int main(){
    rail();

}