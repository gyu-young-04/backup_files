#include <iostream>
#include <string>
#include <cmath>
using namespace std;



// 1면의 수가 가장 작은 주사위가 필요한 개수- pow((N-2),2)+(N-2)(N-1)*4
// 위에 pow((N-2),2) N이 3이상일때 
// 옆에 (N-2)(N-1)*4

// 2면의 수의 합이 작은 주사위가 필요한 개수 - N*N - 4 - pow((N-2),2)+4N-4
// 위에 N*N - 4 - pow((N-2),2)
// 옆에 4N-4

// 3면의 수의 합이 작은 주사위가 필요한 개수 - 4

int main(){
    long long N;
    cin>>N;
    int min1=50, min2=100, min3=150;           // 1면 2면 3면의 최솟값 구하기
    int arr[6];
    for(int i=0;i<6;i++){   // A B C D E F
        cin>>arr[i];
    }

    for(int i=0;i<6;i++){           // 1면의 최소
        min1 = min(min1, arr[i]);
    }

    for(int i=0;i<6;i++){           // 2면 최소
        for(int j=i+1;j<6;j++){
            if(i+j==5)
                continue;
            if(min2>arr[i]+arr[j])
                min2=arr[i]+arr[j];
            for(int k=j+1;k<6;k++){
                if(k+j==5 || i+k==5)
                    continue;
                if(min3>arr[i]+arr[j]+arr[k])
                min3=arr[i]+arr[j]+arr[k];
            }
        }
    }
          // 3 면이 최소
    if(N==1){
        long long max=arr[0];
        long long sum=0;
        for(int i=1;i<6;i++){
            if(max<arr[i])
                max=arr[i];
        }
        for(int i=0;i<6;i++){
            sum+=arr[i];
        }
        cout<<sum-max<<endl;
        return 0;
    }
    if(N==2){
        cout<<min3*4+min2*4<<endl;
        return 0;
    }
    long long answer=(5*N*N-16*N+12)*min1+min2*(8*N-12)+min3*4;
    cout<<answer<<endl;
    return 0;
}

// min() max()  함수를 이용하기

// 분명 컴파일 되는데 백준이 이상해