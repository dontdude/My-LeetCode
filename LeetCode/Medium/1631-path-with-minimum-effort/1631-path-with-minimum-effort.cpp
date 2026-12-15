class Solution {
    int dx[4] = {0, 0, 1, -1};
    int dy[4] = {1, -1, 0, 0};
public:
    int minimumEffortPath(vector<vector<int>>& heights) {
        int m = heights.size(), n = heights[0].size();
        vector<vector<int>> maxEffort(m, vector<int>(n, INT_MAX));
        priority_queue<pair<int, pair<int, int>>> pq;

        pq.push({0, {0, 0}});
        maxEffort[0][0] = 0;

        while(!pq.empty()) {
            int effort = -pq.top().first;
            int i = pq.top().second.first;
            int j = pq.top().second.second;
            pq.pop();

            if(i == m - 1 && j == n - 1) return maxEffort[i][j];
            if(effort > maxEffort[i][j]) continue;

            for(int k = 0; k < 4; k++) {
                int x = i + dx[k];
                int y = j + dy[k];

                if((x < 0 || x >= m) || (y < 0 || y >= n))  continue;

                int diff = abs(heights[i][j] - heights[x][y]);
                int nextEffort = max(diff, effort);

                if(maxEffort[x][y] > nextEffort) {
                    maxEffort[x][y] = nextEffort;
                    pq.push({-nextEffort, {x, y}});
                }
            }
        }

        return -1;
    }
};