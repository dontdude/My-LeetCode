class Solution {
public:
    int minCost(int n, vector<int>& cuts) {
        sort(cuts.begin(), cuts.end());
        cuts.insert(cuts.begin(), 0);
        cuts.push_back(n);

        int m = cuts.size();
        vector<vector<int>> dp(m, vector<int>(m, 1e9));

        for(int i = 0; i < m; i++) {
            dp[i][i] = 0;
            if(i < m - 1) dp[i][i + 1] = 0;
        }
        
        for(int i = m - 1; i >= 0; i--) {
            for(int j = i + 2; j < m; j++) {
                for(int k = i + 1; k < j; k++) {
                    dp[i][j] = min(dp[i][j], cuts[j] - cuts[i] + dp[i][k] + dp[k][j]);
                }
            }
        }

        return dp[0][m - 1];
    }
};