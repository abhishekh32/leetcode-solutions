class Solution {
private:
    bool canForm(const string& word, const unordered_set<string>& dict) {
        int n = static_cast<int>(word.size());
        if (n == 0) return false;

        vector<bool> dp(n + 1, false);
        dp[0] = true;

        for (int i = 1; i <= n; ++i) {
            for (int j = 0; j < i; ++j) {
                if (!dp[j]) continue;
                if (dict.count(word.substr(j, i - j))) {
                    dp[i] = true;
                    break;
                }
            }
        }

        return dp[n];
    }

public:
    vector<string> findAllConcatenatedWordsInADict(vector<string>& words) {
        sort(words.begin(), words.end(), [](const string& a, const string& b) {
            return a.size() < b.size();
        });

        unordered_set<string> dict;
        vector<string> ans;

        for (const string& w : words) {
            if (w.empty()) continue;
            if (canForm(w, dict)) {
                ans.push_back(w);
            }
            dict.insert(w);
        }

        return ans;
    }
};