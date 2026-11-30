class Solution {
public:
    bool isMatch(string s, string p) {
        int n1 = s.size(), n2 = p.size();
        vector<vector<char>> dp(n1 + 1, vector<char>(n2 + 1, 0));
        dp[0][0] = 1;

        for(int j = 2; j <= n2 && p[j - 1] == '*'; j += 2) {
            dp[0][j] = 1;
        }

        for(int i = 1; i <= n1; i++) {
            for(int j = 1; j <= n2; j++) {
                if(p[j - 1] == '.' || s[i - 1] == p[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1];
                } else if(p[j - 1] == '*') {
                    char prev_char = j > 1 ? p[j - 2] : '.';

                    dp[i][j] |= dp[i][j - 2];   // take 0 elem from this prev_char * pair

                    if(prev_char == '.' || s[i - 1] == prev_char) {
                        dp[i][j] |= dp[i - 1][j];   // take one count of prev char to match with i
                    }
                }
            }
        }

        return dp[n1][n2];
    }
};