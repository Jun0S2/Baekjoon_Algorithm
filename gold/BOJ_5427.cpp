// https://acmicpc.net/problem/5427
#include <iostream>
#include <queue>
#include <string>
#include <vector>
using namespace std;

const int dx[] = {-1,1,0,0};
const int dy[] = {0,0,-1,1};
const int EMPTY = 0, VISITED = 2, FIRE = -1, WALL = -2;

int N, M;   // N: 가로, M: 세로
vector<vector<int>> board;

bool outside(int x, int y) {
    return x < 0 || y < 0 || x >= M || y >= N;
}

// 탈출 시간을 반환, 못 나가면 -1
int escape(int sx, int sy, queue<pair<int,int>>& fires) {
    queue<pair<int,int>> person;
    person.push({sx, sy});
    board[sx][sy] = VISITED;
    int time = 0;

    while (!person.empty()) {
        time++;

        // 1. 불이 1초 번짐
        for (int n = fires.size(); n > 0; n--) {
            auto [x, y] = fires.front();
            fires.pop();
            for (int d = 0; d < 4; d++) {
                int nx = x + dx[d], ny = y + dy[d];
                if (outside(nx, ny)) continue;
                if (board[nx][ny] == WALL || board[nx][ny] == FIRE) continue;
                board[nx][ny] = FIRE;
                fires.push({nx, ny});
            }
        }

        // 2. 상근이가 1초 이동
        for (int n = person.size(); n > 0; n--) {
            auto [x, y] = person.front();
            person.pop();
            for (int d = 0; d < 4; d++) {
                int nx = x + dx[d], ny = y + dy[d];
                if (outside(nx, ny)) return time;
                if (board[nx][ny] != EMPTY) continue;
                board[nx][ny] = VISITED;
                person.push({nx, ny});
            }
        }
    }
    return -1;
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T;
    cin >> T;
    while (T--) {
        cin >> N >> M;
        board.assign(M, vector<int>(N, EMPTY));
        queue<pair<int,int>> fires;
        int sx = 0, sy = 0;

        for (int i = 0; i < M; i++) {
            string row;
            cin >> row;
            for (int j = 0; j < N; j++) {
                if (row[j] == '#') board[i][j] = WALL;
                else if (row[j] == '@') { sx = i; sy = j; }
                else if (row[j] == '*') { board[i][j] = FIRE; fires.push({i, j}); }
            }
        }

        int ans = escape(sx, sy, fires);
        if (ans == -1) cout << "IMPOSSIBLE\n";
        else cout << ans << "\n";
    }
}