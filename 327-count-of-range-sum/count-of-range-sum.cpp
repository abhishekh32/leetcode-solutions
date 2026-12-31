#include <vector>
using namespace std;

class Solution {
public:
    int countRangeSum(vector<int>& nums, int lower, int upper) {
        int n = static_cast<int>(nums.size());
        vector<long long> prefix(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        vector<long long> temp(n + 1, 0);
        return mergeCount(prefix, temp, 0, n + 1, lower, upper);
    }

private:
    int mergeCount(vector<long long>& prefix, vector<long long>& temp,
                   int left, int right, long long lower, long long upper) {
        if (right - left <= 1) {
            return 0;
        }

        int mid = left + (right - left) / 2;
        int count = mergeCount(prefix, temp, left, mid, lower, upper)
                  + mergeCount(prefix, temp, mid, right, lower, upper);

        // Count valid (i, j) pairs with i in [left, mid) and j in [mid, right)
        int lo = left;
        int hi = left;
        for (int j = mid; j < right; ++j) {
            long long minVal = prefix[j] - upper;
            long long maxVal = prefix[j] - lower;

            while (lo < mid && prefix[lo] < minVal) {
                ++lo;
            }
            while (hi < mid && prefix[hi] <= maxVal) {
                ++hi;
            }
            count += (hi - lo);
        }

        // Standard merge of [left, mid) and [mid, right)
        int i = left, j = mid, k = left;
        while (i < mid && j < right) {
            if (prefix[i] <= prefix[j]) {
                temp[k++] = prefix[i++];
            } else {
                temp[k++] = prefix[j++];
            }
        }
        while (i < mid) temp[k++] = prefix[i++];
        while (j < right) temp[k++] = prefix[j++];

        for (int idx = left; idx < right; ++idx) {
            prefix[idx] = temp[idx];
        }

        return count;
    }
};