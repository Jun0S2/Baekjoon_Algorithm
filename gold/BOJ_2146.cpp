// https://acmicpc.net/problem/2146
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

int N; 
vector<vector<int>>map;
const int dx [] = {-1,1,0,0};
const int dy [] = {0,0,-1,1};
vector<vector<pair<int,int>>>islands;
int island = 1;
// util
void print() {
    for(int i = 0 ; i<N; i ++) {
        for(int j = 0 ; j<N; j++) {
            cout << map[i][j];
        }
        cout <<endl;
    }
    cout << endl;
}
void input() {
    cin >> N;
    int ip;
    map.assign(N,vector<int>(N,0));
    for(int i = 0 ; i<N; i ++) {
        for(int j = 0 ; j<N; j++) {
            cin>>ip;
            map[i][j] = ip;
        }
    }
}
void bfs(int& a, int&b, vector<vector<bool>> & v) {
    queue<pair<int,int>> q;
    q.push({a,b});
    v[a][b] = true;
    islands[island].push_back({a,b});
    map[a][b] = -1 * island;

    while(!q.empty()) {
        auto [x,y] = q.front();
        q.pop();
        for(int d = 0 ; d<4 ; d++) {
            int nx = x + dx[d];
            int ny = y + dy[d];
            if(nx<0||ny<0||nx>=N||ny>=N) continue;
            if(map[nx][ny]==0) continue;
            if(v[nx][ny]) continue;
            v[nx][ny] = true;
            q.push({nx,ny});
            islands[island].push_back({nx,ny});
            map[nx][ny] = -1 * island;
        }
    }
}
// island 식별 
void seperate() {
    islands.push_back({});
    vector<vector<bool>> v(N,vector<bool>(N,0)); // visited
    for(int i = 0 ; i<N; i++) {
        for(int j = 0 ;j<N; j++) {
            if(!v[i][j]&& map[i][j]==1) {
                islands.push_back({});
                bfs(i,j,v);
                island++;
            }
        }
    }
}

int expand (int idx) {
    vector<vector<int>> dist(N,vector<int>(N,0));
    vector<vector<bool>> visited(N,vector<bool>(N,0));
    queue<pair<int,int>> q;
    int curr = idx * -1;
    for(auto x : islands[idx]) {
        q.push(x);
    }
    while(!q.empty()) {
        auto [x,y] = q.front();
        q.pop();
        // 좌표 사방탐색 하여
        for(int d = 0 ; d<4 ; d++ ){
            int nx = dx[d]+x;
            int ny = dy[d]+y;
            if(nx<0||ny<0||nx>=N||ny>=N) continue;
            if(visited[nx][ny]) continue;
            if(map[nx][ny]==curr) continue; // 같은 섬 do nothing
            if(map[nx][ny]==0) { // 물길 -> dist 추가 
                dist[nx][ny] = dist[x][y]+1;
                q.push({nx,ny});
                visited[nx][ny] = true;
            } else { // 야르렁 다른섬을 찾았다.
                return dist[x][y];
            }
        }
    }
    return -1;
}
void bridge() {
    int ans = 1e9;
    for(int i = 1 ;i<island; i++) {
        // cout << i<<endl;
        ans = min(ans, expand(i));
    }
    cout << ans;
}
int main() {
    input();
    seperate();
    // print();
    bridge();

}
