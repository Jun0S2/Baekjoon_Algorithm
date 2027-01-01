//https://acmicpc.net/problem/16920
#include <iostream>
#include <queue>
#include <vector>
#include <tuple>
using namespace std;
int N,M,P;
int map[1001][1001];
int S[10]; //확장 속도 -> multiplier of the players 
int CNT[10];
const int dx [] = {-1,1,0,0};
const int dy [] = {0,0,-1,1};
queue<pair<int,int>>players[10];
// util
void print() {
    for(int i = 0 ; i<N; i ++) {
        for(int j = 0 ; j<M; j++) {
            cout << map[i][j];
        }
        cout <<endl;
    }
    cout << endl;
}

void input() {
    cin >> N>>M>>P;
    char ip;
    for(int i=1; i<=P; i++) cin >> S[i];
    for(int i = 0 ; i<N; i ++) {
        for(int j = 0 ; j<M; j++) {
            cin>>ip;
            if(ip=='.') map[i][j] = 0;
            else if (ip=='#') map[i][j] = -1;
            else { 
                int person = ip-'0';
                map[i][j] = person;
                players[person].push({i,j});
                CNT[person]++;
            }
        }
    }

}

void bfs(int& index) {
    auto& q = players[index];
    for (int step = 0; step < S[index] && !q.empty(); step++) {
        int size = q.size();
        while (size--) {
            auto [x,y] = q.front();
            q.pop();
            for(int d = 0 ; d<4; d++ ){
                int nx = x +dx[d];
                int ny = y + dy[d];
                if(nx<0||ny<0||nx>=N||ny>=M) continue;
                if(map[nx][ny]!=0) continue;
                // empty 
                map[nx][ny] = index;
                q.push({nx,ny});
                CNT[index]++;
            }
        }
    }
}
void simulate() {
    bool moved = true;
    while(moved) {
        moved = false;
        // starts with the players 
        for (int i = 1; i<=P ; i++) {
            int prev = CNT[i];
            bfs(i);
            if(CNT[i]>prev) moved = true;
        }
    }
}
int main() {
    input();
    // print();
    simulate();
    // print();
    for(int i = 1 ; i<=P; i++) {
        cout << CNT[i] << " ";
    }
}
