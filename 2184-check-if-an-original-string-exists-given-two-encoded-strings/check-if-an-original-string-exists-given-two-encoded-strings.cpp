class Solution {
public:
    bool possiblyEquals(string s1, string s2) {
        int n1 = static_cast<int>(s1.size());
        int n2 = static_cast<int>(s2.size());

        // Encode (i, j, diff + OFFSET) into a single key for memoization.
        // Offset of 2000 safely covers sums of up to 3-digit numbers across length <= 40.
        constexpr int OFFSET = 2000;
        unordered_set<long long> failed;

        auto pack = [&](int i, int j, int diff) -> long long {
            return (static_cast<long long>(i) << 32) |
                   (static_cast<long long>(j) << 16) |
                   static_cast<long long>(diff + OFFSET);
        };

        auto dfs = [&](auto& self, int i, int j, int diff) -> bool {
            if (i == n1 && j == n2) {
                return diff == 0;
            }

            long long key = pack(i, j, diff);
            if (failed.count(key)) {
                return false;
            }

            // 1. Match equal lowercase letters when aligned.
            if (i < n1 && j < n2 && diff == 0 && s1[i] == s2[j]) {
                if (self(self, i + 1, j + 1, 0)) {
                    return true;
                }
            }

            // 2. Expand 1..3 consecutive digits in s1.
            if (i < n1 && isdigit(static_cast<unsigned char>(s1[i]))) {
                int val = 0;
                for (int k = i; k < n1 && k < i + 3 && isdigit(static_cast<unsigned char>(s1[k])); ++k) {
                    val = val * 10 + (s1[k] - '0');
                    if (self(self, k + 1, j, diff + val)) {
                        return true;
                    }
                }
            }

            // 3. Expand 1..3 consecutive digits in s2.
            if (j < n2 && isdigit(static_cast<unsigned char>(s2[j]))) {
                int val = 0;
                for (int k = j; k < n2 && k < j + 3 && isdigit(static_cast<unsigned char>(s2[k])); ++k) {
                    val = val * 10 + (s2[k] - '0');
                    if (self(self, i, k + 1, diff - val)) {
                        return true;
                    }
                }
            }

            // 4. Consume one wildcard unit from s2's side using s1[i].
            if (i < n1 && islower(static_cast<unsigned char>(s1[i])) && diff < 0) {
                if (self(self, i + 1, j, diff + 1)) {
                    return true;
                }
            }

            // 5. Consume one wildcard unit from s1's side using s2[j].
            if (j < n2 && islower(static_cast<unsigned char>(s2[j])) && diff > 0) {
                if (self(self, i, j + 1, diff - 1)) {
                    return true;
                }
            }

            failed.insert(key);
            return false;
        };

        return dfs(dfs, 0, 0, 0);
    }
};