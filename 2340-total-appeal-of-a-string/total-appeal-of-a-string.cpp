class Solution {
public:
    long long appealSum(string s) {
        int n = static_cast<int>(s.size());
        vector<int> lastPos(26, -1);
        long long total = 0;

        for (int i = 0; i < n; ++i) {
            int c = s[i] - 'a';
            total += static_cast<long long>(i - lastPos[c]) * (n - i);
            lastPos[c] = i;
        }

        return total;
    }
};