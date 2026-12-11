#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = static_cast<int>(s.size());
        int m = static_cast<int>(t.size());

        // Case 0: Already a subsequence with 0 replacements.
        int sp = 0;
        for (int tp = 0; tp < m && sp < n; ++tp) {
            if (s[sp] == t[tp]) {
                ++sp;
            }
        }
        if (sp == n) {
            return true;
        }

        // leftEnd[i]: smallest index in t where s[0..i-1] ends as a subsequence.
        vector<int> leftEnd(n, m);
        leftEnd[0] = -1;
        int tIdx = 0;
        for (int i = 1; i < n; ++i) {
            while (tIdx < m && t[tIdx] != s[i - 1]) {
                ++tIdx;
            }
            if (tIdx == m) {
                break;
            }
            leftEnd[i] = tIdx;
            ++tIdx;
        }

        // rightStart[i]: largest index in t where s[i+1..n-1] starts as a subsequence.
        vector<int> rightStart(n, -1);
        rightStart[n - 1] = m;
        tIdx = m - 1;
        for (int i = n - 2; i >= 0; --i) {
            while (tIdx >= 0 && t[tIdx] != s[i + 1]) {
                --tIdx;
            }
            if (tIdx < 0) {
                break;
            }
            rightStart[i] = tIdx;
            --tIdx;
        }

        // Case 1: Replace s[i] using a character in t strictly between leftEnd[i] and rightStart[i].
        for (int i = 0; i < n; ++i) {
            if (leftEnd[i] < m && rightStart[i] >= 0 && rightStart[i] - leftEnd[i] >= 2) {
                return true;
            }
        }

        return false;
    }
};