// https://acmicpc.net/problem/1600

#include <iostream>
#include <queue>
#include <vector>
#include <tuple>
using namespace std;
// 문제 keyword: 최소한의 동작. -> BFS 
int K,W,H;
vector<vector<bool>>map;
int dist[200][200][31];   // 전역 -> 0 가 들어감. 
// 0~3 : monkey , 4~ 11 : horse
const int dx [] = {-1,1,0,0, -2, -1, 1, 2, -2, -1, 1, 2};
const int dy [] = {0,0,-1,1, 1,2,2,1,-1,-2,-2,-1};

void input() {
    cin >> K;
    cin >> W >> H;
    int ip;
    map.assign(H,vector<bool>(W,0));
    for(int i = 0 ; i<H; i ++) {
        for(int j = 0 ; j<W; j++) {
            cin>>ip;
            map[i][j] = ip;
        }
    }
    // 자료 구조에 대한 고민 
    // 1. 일단 K 번만 움직일 수 있음- > 즉 말의 움직임을 몇번 누적했는지 Track
    // 2. distnace -> 원숭이던 말이던 일단 동작도 몇번 했는지 저장해야함
    // dist[x][y][k]=action 
}
int bfs() {
    queue<tuple<int,int,int>> q; 
    q.push({0,0,0}); // always start from zero
    int D = 4;
    // i dont think i need visited because i already have distnace
    while(!q.empty()) {
        auto[x,y,k] = q.front(); q.pop();
        D = (k<K) ? 12 : 4 ;
        if(x==H-1 && y == W-1) return dist[x][y][k];
        for(int d = 0 ; d<D; d++) {
            int nx = x + dx[d];
            int ny = y + dy[d];
            int nk = (d < 4) ? k : k+1; // you can jump
            if(nx<0||ny<0||nx>=H||ny>=W) continue;
            if(map[nx][ny]) continue; // 벽 
            if(dist[nx][ny][nk]>0) continue; 

            q.push({nx,ny,nk});
            dist[nx][ny][nk] = dist[x][y][k]+1;
        }
    }
    return -1;
}
int main() {
    input();
    int ans = bfs();
    cout << ans;
}
