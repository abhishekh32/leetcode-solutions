class Solution {
public:
    bool isInterleave(string s1, string s2, string s3) {
        int n = static_cast<int>(s1.size());
        int m = static_cast<int>(s2.size());
        if (n + m != static_cast<int>(s3.size())) {
            return false;
        }

        vector<bool> dp(m + 1, false);
        dp[0] = true;

        for (int i = 0; i <= n; ++i) {
            if (i > 0) {
                dp[0] = dp[0] && (s1[i - 1] == s3[i - 1]);
            }
            for (int j = 1; j <= m; ++j) {
                bool fromS1 = (i > 0) && dp[j] && (s1[i - 1] == s3[i + j - 1]);
                bool fromS2 = dp[j - 1] && (s2[j - 1] == s3[i + j - 1]);
                dp[j] = fromS1 || fromS2;
            }
        }

        return dp[m];
    }
};