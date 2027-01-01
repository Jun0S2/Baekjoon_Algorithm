// https://acmicpc.net/problem/14442
#include <iostream>
#include <queue>
#include <vector>
#include <tuple>
using namespace std;

vector<vector<int>> map;
int N,M,K;
int dist[1000][1000][11];
const int dx[] = {-1,1,0,0};
const int dy[] = {0,0,-1,1};
void print() {
    for(int i=0;i<N;i++) {
        for(int j = 0 ; j<M; j++) {
            cout << map[i][j];
        }
        cout<<endl;
    }
}
void input() {
    cin>>N>>M>>K;
    map.assign(N,vector<int>(M,0));
    string input;
    for(int i = 0 ;i<N;i++) {
        cin >> input;
        for(int j = 0 ; j<M;j++) {
            map[i][j] = input[j]-'0';
        }
    }
}
// dist[x][y][0] : 벽 안부수고 온 거리
// dist[x][y][1] : 벽 부수고 온 거리
// dist = 0 : x visited 
int simulate() {
    dist[0][0][0] = 1; //시작점
    queue<tuple<int,int,int>> q;
    q.push({0,0,0});

    while(!q.empty()) {
        auto [x,y,b] = q.front();
        q.pop();
        if(x==N-1 && y==M-1) return dist[x][y][b];

        for (int d =0;d<4 ; d++) {
            int nx = x+dx[d];
            int ny = y+dy[d];
            int nb=b;
            if(nx<0||ny<0||nx>=N||ny>=M) continue;
    
            if(map[nx][ny]==1) { // 벽 
                if(nb==K) continue; // 이미 최대치로 부섰음
                else nb = b+1; // 이번에는 부순다
            }

            if(dist[nx][ny][nb]>0) continue; // 이미 방문함 
            dist[nx][ny][nb] = dist[x][y][b] +1;
            q.push({nx,ny,nb});
        }
    }
    return -1;
}
int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    input();
    int ans = simulate();
    cout << ans;
    return 0;
}
