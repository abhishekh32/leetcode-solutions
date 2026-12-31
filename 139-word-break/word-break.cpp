class Solution {
public:
    bool wordBreak(string s, vector<string>& wordDict) {
        int n = static_cast<int>(s.size());
        unordered_set<string> dict;
        dict.reserve(wordDict.size());

        int maxLen = 0;
        for (const string& word : wordDict) {
            dict.insert(word);
            maxLen = max(maxLen, static_cast<int>(word.size()));
        }

        vector<bool> dp(n + 1, false);
        dp[0] = true;

        for (int i = 1; i <= n; ++i) {
            int start = max(0, i - maxLen);
            for (int j = i - 1; j >= start; --j) {
                if (dp[j] && dict.find(s.substr(j, i - j)) != dict.end()) {
                    dp[i] = true;
                    break;
                }
            }
        }

        return dp[n];
    }
};