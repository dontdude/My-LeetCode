class Solution {
public:
    int minimumTime(int n, vector<vector<int>>& relations, vector<int>& time) {
        vector<vector<int>> graph(n);
        vector<int> indegree(n, 0);

        for(const auto& relation : relations) {
            graph[relation[0] - 1].push_back(relation[1] - 1);
            indegree[relation[1] - 1]++;
        }

        queue<int> q;
        vector<int> dp(n, 0);

        for(int i = 0; i < n; i++) {
            if(indegree[i] == 0) {
                q.push(i);
                dp[i] = time[i];
            }
        }

        int result = 0;

        while(!q.empty()) {
            int u = q.front();
            q.pop();

            result = max(result, dp[u]);

            for(const int & v : graph[u]) {
                dp[v] = max(dp[v], dp[u] + time[v]);
                if(--indegree[v] == 0) {
                    q.push(v);
                }
            }
        }

        return result;
    }
};