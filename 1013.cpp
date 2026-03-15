#include <iostream>
#include <string>
using namespace std;


int main(){
    int n;
    cin>>n;
    string str;
    while(n--){
        cin>>str;
        bool answer;
        int i;
        int len=str.size();
        if(len==1){
            answer=false;
        }
        // 10011001 `10011011
        for(i=0;i<len;i++){                     // 반복문 다시 돌아왔을때 i를 증가시키고 조건식을 확인한다
            if(str[i]=='0' && str[i+1]=='1'){
                i+=1;
                continue;
            }
            else if(len-2==i){
                answer=false;
                break;
            }

            // 10011001 10011101
            // 100   1001  1000
            else if (str[i]=='1' && str[i+1]=='0'&& str[i+2]=='0'){
                for(int k=i+3;k<len;k++){
                    if(k<len-1 &&str[k]=='1'&&str[k+1]=='0'){
                        if(str[k+2]=='0'&&str[k-1]=='1'){
                            i=k-1;
                            break;
                        }
                        if(str[k+2]=='0'&&str[k-1]=='0'){
                            i=-1;
                            answer=false;
                            break;
                        }
                        i=k;
                        break;
                    }
                    if(k==len-1&&str[k]=='1'){
                        i=k;
                        answer=true;
                        break;
                    }
                }
                if(i==-1)
                    break;
                continue;
            }
            answer=false;
            break;
            
        }
        if(i==len){
                answer=true;
        }

        answer?cout<<"YES"<<endl:cout<<"NO"<<endl;


    //  01        
    //  100 이후 0 n개 1 k개 붙인수도 가능
    //  100 1                                       
    //  100 01 100 11   
    //  100 001  100 011  100 111
    //  100 0001  100 0011  100 0111  100 1111

    // 1다음에 0이 나올수 있는 경우는 시작 '100' 밖에
    // 01 10001 01 1001 (o)
    // 01 10001                // 100 이후 끝에 100이 연결된 경우

    // 지워버리는 코드를 작성했지만 항상 사고가 고정되어있으면 안된다
    // 지우지 말고 인덱스를 하나씩 증가시키며 확인해가는 과정으로 풀어보자
    // 1001001 을 처리할때 주의해야한다

    }
}