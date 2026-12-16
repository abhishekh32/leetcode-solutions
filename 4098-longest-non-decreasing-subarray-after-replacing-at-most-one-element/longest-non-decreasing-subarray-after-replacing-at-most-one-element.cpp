#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        if (n <= 1) return n;

        vector<int> left(n, 1), right(n, 1);
        for (int i = 1; i < n; ++i) {
            if (nums[i] >= nums[i - 1]) {
                left[i] = left[i - 1] + 1;
            }
        }

        for (int i = n - 2; i >= 0; --i) {
            if (nums[i] <= nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        int ans = *max_element(left.begin(), left.end());
        for (int i = 0; i < n; ++i) {
            int l = (i > 0) ? left[i - 1] : 0;
            int r = (i + 1 < n) ? right[i + 1] : 0;
            if (i > 0 && i + 1 < n && nums[i - 1] <= nums[i + 1]) {
                ans = max(ans, l + 1 + r);
            } else {
                ans = max({ans, l + 1, r + 1});
            }
        }

        return ans;
    }
};