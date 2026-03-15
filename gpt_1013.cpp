#include <iostream>
#include <string>
using namespace std;

int main(){
    int n;
    cin >> n;
    string str;

    while(n--){
        cin >> str;
        int i = 0;
        int len = str.size();
        bool ok = true;

        while(i < len){
            if(i+1 < len && str[i]=='0' && str[i+1]=='1'){ // "01"
                i += 2;
            }
            else if(i+2 < len && str[i]=='1' && str[i+1]=='0' && str[i+2]=='0'){ // "100+1+"
                i += 3;
                while(i < len && str[i] == '0') i++;   // 0이 여러 개
                if(i == len || str[i] != '1'){ ok=false; break; }
                while(i < len && str[i] == '1') i++;   // 1이 여러 개
            }
            else{
                ok = false;
                break;
            }
        }

        cout << (ok ? "YES" : "NO") << '\n';
    }
}