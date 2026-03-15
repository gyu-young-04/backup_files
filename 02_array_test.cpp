#include <iostream>
#include <stdexcept>
#include <vector>
using namespace std;

class GameEntry {				// a game score entry -  게임점수와 이용자의 이름을 저장하는 객체
    public:
        GameEntry(const string& n="", int s=0);	// constructor - 상수를 의미하며 const된 변수는 값을 바꿀수없다
        // 디폴트 매개변수로서 매개변수 입력이 없다면 사용자-"" (빈칸)  점수는 0점으로 초기화
        string getName() const;			// get player name
        int getScore() const;			// get score
    private:
        string name;				// player's name
        int score;					// player's score
};

GameEntry::GameEntry(const string &n, int s) // constructor     생성자 설정
    : name(n), score(s)         // name=n 은 대입연산이 또 필요하지만 이 방식은 바로 변수에 저장 가능
{
}
// accessors
string GameEntry::getName() const { return name; }
int GameEntry::getScore() const { return score; }



class Scores                    // gameEntry 객체의 배열관리
{ // stores game high scores
    public:
        Scores(int maxEnt = 10);      // constructor    // 생성자 - 매개변수 입력 없을시 최점 10점 자동인식
        ~Scores();                    // destructor
        void add(const GameEntry &e); // add a game entry           // 어떤 이용자의 이름과 점수가 저장된 객체를 불러와서 함수에 이용
        GameEntry remove(int i);       // remove the ith entry

    private:
        int maxEntries;     // maximum number of entries            최대이용자수
        int numEntries;     // actual number of entries             실제이용자수
        GameEntry *entries; // array of game entries                GameEntry 객체들을 저장하기 위해 동적으로 할당된 배열의 포인터입니다
};

Scores::Scores(int maxEnt)
{                                        // constructor
    maxEntries = maxEnt;                 // save the max size
    entries = new GameEntry[maxEntries]; // allocate array storage      gameentry 객체를 저장할 동적 배열 설정
    numEntries = 0;                      // initially no elements       아직 객체 저장 안됨
}

Scores::~Scores()
{ // destructor
    delete[] entries;
}

void Scores::add(const GameEntry &e) // add a game entry "e"        // e라는 gameentry 객체를 참조해서 (대신 변동은 안됨 - 기존객체 보호)
{                                
    int newScore = e.getScore();                 // score to add
    if (numEntries == maxEntries)
    { // the array is full
        if (newScore <= entries[maxEntries - 1].getScore())
            return; // not high enough - ignore
        else
            entries[maxEntries - 1]=e;
    }
    else{
        numEntries++; // if not full, one more entry  7
        entries[numEntries - 1]=e;      // 일단 6번째 칸에 넣기
        int i=numEntries - 1;    // 점수 비교해서 객체 교환
        int j;
        int key=e.getScore();
        while(j>=0 && entries[j].getScore()<key){
            j=i-1;
            GameEntry k=entries[j+1];
            entries[j+1]=entries[j];
            entries[j]=k;
            i--;
        }
    }

    //maxEntries를 초과하는 경우 가장 낮은 값을 삭제하고 새로운 점수를 추가
    //entries는 score순으로 정렬되어 있음 (가장 높은 점수 entries[0])

  
}

GameEntry Scores::remove(int i) // no need for "throw()" syntax in modern C++
{
    if (i < 0 || i >= numEntries) // invalid index
        throw std::out_of_range("Invalid index");

    GameEntry e = entries[i]; // save the removed object
    for (int j = i + 1; j < numEntries; j++)
        entries[j - 1] = entries[j]; // shift entries left
    numEntries--;                    // one fewer entry
    return e;                        // return the removed object
}

int main(){
    
}