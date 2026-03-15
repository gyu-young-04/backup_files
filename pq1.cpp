#include <iostream>
#include <queue>
using namespace std;

int main(){

    // Create a max-heap priority queue (default)
    string wrds[] {"one", "two", "three", "four"};
    //priority_queue<string> pq {begin(wrds), end(wrds)};
    priority_queue<string, vector<string>, greater<string>> pq {begin(wrds),end(wrds)};

    cout << "Elements removed from priority queue in order:\n";

    // Remove elements (largest element comes out first)
    while (!pq.empty()){
        cout << pq.top() << " ";
        pq.pop();
    }

    return 0;
}

