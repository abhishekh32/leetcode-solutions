class Solution {
private:
    static constexpr int INF = 1e9;

    int dfs(int mask,
            int m,
            const string& target,
            const vector<array<int, 26>>& counts,
            vector<int>& memo) {
        if (mask == 0) return 0;
        if (memo[mask] != -1) return memo[mask];

        int first = 0;
        while (first < m && ((mask >> first) & 1) == 0) {
            ++first;
        }
        char needChar = target[first];

        int best = INF;
        for (const auto& cnt : counts) {
            if (cnt[needChar - 'a'] == 0) continue; // Must cover the first uncovered char

            array<int, 26> avail = cnt;
            int nextMask = mask;

            for (int i = first; i < m; ++i) {
                if (((mask >> i) & 1) == 0) continue;
                int idx = target[i] - 'a';
                if (avail[idx] > 0) {
                    --avail[idx];
                    nextMask &= ~(1 << i);
                }
            }

            int sub = dfs(nextMask, m, target, counts, memo);
            if (sub != INF) {
                best = min(best, 1 + sub);
            }
        }

        return memo[mask] = best;
    }

public:
    int minStickers(vector<string>& stickers, string target) {
        int m = static_cast<int>(target.size());

        // Count frequency of each letter in every sticker
        vector<array<int, 26>> rawCounts;
        rawCounts.reserve(stickers.size());
        array<int, 26> targetUnion{};

        for (const string& s : stickers) {
            array<int, 26> cnt{};
            for (char c : s) {
                ++cnt[c - 'a'];
                targetUnion[c - 'a'] = 1;
            }
            rawCounts.push_back(cnt);
        }

        // Quick impossibility check
        for (char c : target) {
            if (targetUnion[c - 'a'] == 0) return -1;
        }

        // Prune stickers dominated by another sticker
        int n = static_cast<int>(rawCounts.size());
        vector<bool> dominated(n, false);
        for (int i = 0; i < n; ++i) {
            if (dominated[i]) continue;
            for (int j = 0; j < n; ++j) {
                if (i == j || dominated[j]) continue;
                bool jDominatesI = true;
                for (int c = 0; c < 26; ++c) {
                    if (rawCounts[j][c] < rawCounts[i][c]) {
                        jDominatesI = false;
                        break;
                    }
                }
                if (jDominatesI) {
                    dominated[i] = true;
                    break;
                }
            }
        }

        vector<array<int, 26>> counts;
        for (int i = 0; i < n; ++i) {
            if (!dominated[i]) counts.push_back(rawCounts[i]);
        }

        int fullMask = (1 << m) - 1;
        vector<int> memo(1 << m, -1);

        int ans = dfs(fullMask, m, target, counts, memo);
        return (ans == INF) ? -1 : ans;
    }
};