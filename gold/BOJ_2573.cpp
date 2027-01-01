// https://acmicpc.net/problem/2573
#include <iostream>
#include <queue>
#include <vector>
#include <tuple>
using namespace std;
vector<vector<int>> map;
int N,M,K;
const int dx[] = {-1,1,0,0};
const int dy[] = {0,0,-1,1};
vector<pair<int,int>> ice;

// after 1 year
bool melt() {
    if(ice.empty()) return false;
    vector<int> amount (ice.size(),0); // ice 좌표마다 - 할 값
    for(int i = 0 ; i<ice.size();i++) {
        auto [x,y] = ice[i]; // i번째 얼음의 좌표 
        for(int d = 0 ;d<4; d++) {
            if(map[x+dx[d]][y+dy[d]]==0) amount[i]++;
        }
    }
    vector<pair<int,int>> temp;
    for(int i = 0 ;i<ice.size();i++) {
        auto [x,y] = ice[i];
        map[x][y] = max(0, map[x][y]-amount[i]);
        if(map[x][y]>0) temp.push_back({x,y});
    } 
    ice = temp;
    return true;
}

void input() {
    cin>>N>>M;
    map.assign(N,vector<int>(M,0));
    int input;
    for(int i = 0 ;i<N;i++) {
        for(int j = 0 ; j<M;j++) {
            cin >> input;
            map[i][j] = input;
            if(map[i][j]!=0) ice.push_back({i,j});
        }
    }
}
void visit(int& a, int& b, vector<vector<bool>>& visited ) {
    queue<pair<int,int>> q;
    q.push({a,b});
    visited[a][b] = true;
    while(!q.empty()) {
        auto [x,y] = q.front();
        q.pop();
        for(int d = 0 ; d<4 ; d++) {
            int nx = x+dx[d];
            int ny = y+dy[d];
            if(nx<0||ny<0||nx>=N||ny>=M) continue;
            if(visited[nx][ny])continue;
            if(map[nx][ny]==0) continue;
            visited[nx][ny] = true;
            q.push({nx,ny});
        }
    }
}
int counter (){
    int cnt = 0;
    vector<vector<bool>> visited(N, vector<bool>(M,0));
    for(auto [i,j] : ice) {
        if(!visited[i][j]) {
            cnt++;
            visit(i, j, visited);
        }
    }
    return cnt;
}

int run () {
//melt 가 false 인데 두덩이 이상 분리 안돼면 0 출력
    int year = 0 ;
    if(counter()>=2) return 0;
    while(melt()) { // melt true일때만
        year++;
        if(counter()>=2) {
            return year;
        }
    }
    return 0;
}
int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    input();
    int ans = run();
    cout << ans;
    return 0;
}
