class Solution {
    int dx[4] = {0, 0, 1, -1};
    int dy[4] = {1, -1, 0, 0};
public:
    int shortestPath(vector<vector<int>>& grid, int k) {
        int m = grid.size(), n = grid[0].size();
        if(m == 1 && n == 1)  {
            if(grid[0][0] == 1 && k == 0)  return -1;
            return 0;
        }

        priority_queue<pair<int, vector<int>>> pq;
        vector<vector<vector<int>>> dist(m, vector<vector<int>>(n, vector<int>(k + 1, INT_MAX)));

        pq.push({0, {0, 0, k}});
        dist[0][0][k] = 0;

        while(!pq.empty()) {
            int step = -pq.top().first;
            int i = pq.top().second[0];
            int j = pq.top().second[1];
            int k_aval = pq.top().second[2];
            pq.pop();

            if(i == m - 1 && j == n - 1)  return dist[i][j][k_aval];
            if(step > dist[i][j][k_aval])  continue;

            for(int dir = 0; dir < 4; dir++) {
                int x = i + dx[dir];
                int y = j + dy[dir];

                if((x < 0 || x >= m) || (y < 0 || y >= n))  continue;

                int next_k_aval = k_aval;
                if(grid[x][y] == 1)  next_k_aval--;

                if(next_k_aval < 0)  continue;

                if(dist[x][y][next_k_aval] > step + 1) {
                    dist[x][y][next_k_aval] = step + 1;
                    pq.push({-(step + 1), {x, y, next_k_aval}});
                }  
            }
        }

        return -1;
    }
};