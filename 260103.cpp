#include <iostream>
#include <string>
#include <vector>
using namespace std;

// 대문자로 문자열 2개 받기

void str1(){    // 문자열을 계속 복사하면서 해결하니 시간초과 메모리 과다사용 발생
                // 일단 int 형태로 길이를 구하고 백트래킹으로 문자열 찾는게 더 효율적임


    int m,n;
    string a,b;
    cin>>a>>b;
    m=a.size(),n=b.size();
    vector<vector<string>> v(m+1,vector<string>(n+1,""));      // 빈공간으로 초기화
    for(int i=1;i<m+1;i++){
        for(int j=1;j<n+1;j++){
            if(a[i-1]==b[j-1]){
                v[i][j]=v[i-1][j-1]+a[i-1];
            }
            else{
                if(v[i-1][j].size()>=v[i][j-1].size())
                    v[i][j]=v[i-1][j];
                else{
                    v[i][j]=v[i][j-1];
                }
            }
        }
    }
    cout<<v[m][n].size()<<"\n";
    cout<<v[m][n]<<"\n";

}

void answer(){
    int m,n;
    string a,b;
    cin>>a>>b;
    m=a.size(),n=b.size();
    vector<vector<int>> v(m+1,vector<int>(n+1,0));      // 빈공간으로 초기화
    for(int i=1;i<m+1;i++){
        for(int j=1;j<n+1;j++){
            if(a[i-1]==b[j-1]){
                v[i][j]=v[i-1][j-1]+1;
            }
            else{
               v[i][j]=max(v[i-1][j],v[i][j-1]);
            }
        }
    }
    // lcs의 길이 먼저 추출함
    // 백트래킹 어케할까?
    string s="";
    int now_m=m,now_n=n;
    while(now_m > 0 && now_n > 0){
        if(v[now_m][now_n]==v[now_m-1][now_n]){
            now_m-=1;
            continue;
        }
        else if(v[now_m][now_n]==v[now_m][now_n-1]){
            now_n-=1;
            continue;
        }
        else{
            now_m-=1,now_n-=1;
            s=a[now_m]+s;
        }
    }
    cout<<v[m][n]<<"\n";
    cout<<s<<"\n";
}


// 문자열을 복사하여 저장할때는 메모리가 많이 쓰인다

// int형의 경우 상대적으로 적은 메모리공간을 차지하기에 일단 lcs길이를 구하고 그걸로 역추적해가는 방법이 더욱 효율적이다

int main(){
    answer();
   
}