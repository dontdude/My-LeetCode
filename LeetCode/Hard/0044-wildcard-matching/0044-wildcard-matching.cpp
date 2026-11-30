class Solution {
public:
    bool isMatch(string s, string p) {
        int n1 = s.size(), n2 = p.size();
        vector<vector<char>> dp(n1 + 1, vector<char>(n2 + 1, 0));
        dp[0][0] = 1;

        for(int j = 1; j <= n2 && p[j - 1] == '*'; j++)  dp[0][j] = 1;  // first few * can match with zero length s

        for(int i = 1; i <= n1; i++) {
            for(int j = 1; j <= n2; j++) {
                if(p[j - 1] == '?' || s[i - 1] == p[j - 1]) {
                    dp[i][j] |= dp[i - 1][j - 1];
                } else if(p[j - 1] == '*') {
                    dp[i][j] |= dp[i - 1][j];  // remove s, keep p that is *
                    dp[i][j] |= dp[i][j - 1]; // remove p that is * and keep s (* mathcing no element)
                    dp[i][j] |= dp[i - 1][j - 1]; // remove both s and p
                }
            }
        }

        return dp[n1][n2];
    }
};