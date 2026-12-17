class Solution {
public:
    int largestPathValue(string colors, vector<vector<int>>& edges) {
        int n = colors.size();
        vector<vector<int>> graph(n);
        vector<int> indegree(n, 0);

        for(const auto edge: edges) {
            graph[edge[0]].push_back(edge[1]);
            indegree[edge[1]]++;
        }

        vector<vector<int>> dp(n, vector<int>(26, 0));

        queue<int> q;
        int nodeProcessed = 0;
        int largestColorVal = 0;

        for(int i = 0; i < n; i++) {
            if(indegree[i] == 0)  {
                q.push(i);
                largestColorVal = max(++dp[i][colors[i] - 'a'], largestColorVal);
                indegree[i]--;
                nodeProcessed++;
            }
        }

        while(!q.empty()) {
            int u = q.front();
            q.pop();

            for(int v: graph[u]) {
                for(int i = 0; i < 26; i++) {
                    dp[v][i] = max(dp[v][i], dp[u][i]);
                }
                
                if(--indegree[v] == 0) {
                    q.push(v);
                    
                    largestColorVal = max(++dp[v][colors[v] - 'a'], largestColorVal);

                    indegree[v]--;
                    nodeProcessed++;
                }
            }
        }

        if(nodeProcessed < n) return -1;
        return largestColorVal;
    }
};