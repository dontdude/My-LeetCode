class Solution {
    int dx[4] = {0, 0, 1, -1};
    int dy[4] = {1, -1, 0, 0};
public:
    int minCost(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        priority_queue<pair<int, pair<int, int>>> pq;
        vector<vector<int>> dist(m, vector<int>(n, INT_MAX));

        dist[0][0] = 0;
        pq.push({0, {0, 0}});

        while(!pq.empty()) {
            auto node = pq.top();
            pq.pop();

            int cost = -node.first;
            int i = node.second.first;
            int j = node.second.second;
            
            if(i == m - 1 && j == n - 1)  return cost;
            if (cost > dist[i][j]) continue;

            for(int k = 0; k < 4; k++) {
                int x = i + dx[k];
                int y = j + dy[k];

                if((x < 0 || x >= m) || (y < 0 || y >= n))  continue;

                int nextCost = cost;
                if(grid[i][j] != k + 1)  nextCost++;  // modify sign

                if(dist[x][y] > nextCost) {
                    dist[x][y] = nextCost;
                    pq.push({-nextCost, {x, y}}); 
                }
            }
        }

        return INT_MAX;
    }
};