class Solution {
public:
    int minCut(string s) {
        int n = static_cast<int>(s.size());
        if (n <= 1) return 0;

        // cuts[i] = minimum cuts needed for prefix s[0..i]
        vector<int> cuts(n);
        for (int i = 0; i < n; ++i) {
            cuts[i] = i; // worst case: cut between every character
        }

        auto expand = [&](int left, int right) {
            while (left >= 0 && right < n && s[left] == s[right]) {
                if (left == 0) {
                    cuts[right] = 0;
                } else {
                    cuts[right] = min(cuts[right], cuts[left - 1] + 1);
                }
                --left;
                ++right;
            }
        };

        for (int center = 0; center < n; ++center) {
            expand(center, center);     // odd-length palindromes
            expand(center, center + 1); // even-length palindromes
        }

        return cuts[n - 1];
    }
};