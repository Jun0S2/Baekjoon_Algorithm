// https://acmicpc.net/problem/13913
#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
using namespace std;

int N,K;
const int dx[] = {-1,1,0,0};
vector<int> map (1000001,0);
int parent[1000001]; // 해당 좌표의 수빈이가 어디에서 왔는지 기록함.
// 나중에 parent[K] 에있는 숫자 보고 거꾸로 올라가면됌.

void input() {
    cin>>N>>K; // 수빈 위치, 동생 위치     
}

void simulate() {
    queue<int> q;
    q.push(N);
    map[N] = 1; // visited// map 에 시간을 기록해야할것같은데.. 

    while(!q.empty()) {
        int x = q.front();
        q.pop();
        // 한칸씩 이동
        for(int d = 0 ;d<2 ;d++) {
            int nx = x + dx[d];
            if(nx<0||nx>100000) continue;
            if(map[nx]>0) continue; // 이미 방문함
            else {
                map[nx] = map[x]+1;
                q.push(nx);
                parent[nx] = x;
            }
        }
        // 순간이동 
        int nx = 2 * x;
        if(nx<0||nx>100000) continue;
        if(map[nx]>0) continue; // 이미 방문함
        map[nx] = map[x]+1;
        q.push(nx);
        parent[nx] = x;
    }
}

void answer() {
    cout << map[K] - 1 << '\n';

    vector<int> path;
    int start = K;
    while(start != N) {
        path.push_back(start);   // parent[start] 말고 인덱스넣기
        start = parent[start];
    }
    path.push_back(N);
    reverse(path.begin(), path.end());

    for(auto c : path) cout << c << " ";
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    input();
    simulate();
    answer();
    return 0;
}
