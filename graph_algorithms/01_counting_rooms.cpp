// 01 — Counting Rooms  [CSES 1192]
// https://cses.fi/problemset/task/1192
//
// Constraints : n & m <= 1000
// Max answer  : n or m => int      <- int or long long?
// Family      : BFS bcoz it explores all connected cells level by level
// NOT DFS bcoz it would cause stack overflow for large grids.
// One snake-shaped room can hold about 10⁶ cells
// Idea        : bfs or dfs , we explore each element in the matrix and count connected components of '.'

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;

    vector<string> grid(n);
    for (int i = 0; i < n; i++) {
        cin >> grid[i];
    }
    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};
    int room_count = 0;
    vector<vector<bool>> visited(n, vector<bool>(m,false));
    for(int i =0; i<n; i++) {
        for(int j =0; j<m; j++) {
            if(grid[i][j] == '#' || visited[i][j])
                continue;
            queue<pair<int,int>> q;
            q.push({i,j});
            while(!q.empty()) {
                auto [x,y] = q.front();
                q.pop();
                if(visited[x][y])
                    continue;
                visited[x][y] = true;
                for(int k = 0; k<4; k++){
                    int nx = x + dr[k];
                    int ny = y + dc[k];
                    if( nx >=0 && nx <n && ny >=0 && ny <m && grid[nx][ny] == '.' && !visited[nx][ny]){
                        q.push({nx, ny});
                    }
                }
            }
            room_count++; // Increment room count once we have visited all the '.' cells of neighboring connected component
        }
    }

    cout << room_count << "\n";
    return 0;
}
