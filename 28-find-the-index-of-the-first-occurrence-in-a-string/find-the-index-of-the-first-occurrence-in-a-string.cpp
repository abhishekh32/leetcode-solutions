#include <string>

using namespace std;

class Solution {
public:
    int strStr(string haystack, string needle) {
        int n = static_cast<int>(haystack.size());
        int m = static_cast<int>(needle.size());
        if (m > n) return -1;

        for (int i = 0; i <= n - m; ++i) {
            int j = 0;
            while (j < m && haystack[i + j] == needle[j]) {
                ++j;
            }
            if (j == m) {
                return i;
            }
        }

        return -1;
    }
};