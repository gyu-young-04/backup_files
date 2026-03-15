#include <iostream>
#include <queue>
using namespace std;

int main()
{

    vector<int> values{21, 22, 12, 3, 24, 54, 56};
    priority_queue<int> pq {less<int>(), values};

    cout << "Elements removed from priority queue in order:\n";

    // Remove elements (largest element comes out first)
    while (!pq.empty())
    {
        cout << pq.top() << " ";
        pq.pop();
    }

    return 0;
}
