#include <unordered_map>
#include <vector>
using namespace std;

class Solution {
public:
    int numberOfArithmeticSlices(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        if (n < 3) {
            return 0;
        }

        vector<unordered_map<long long, int>> dp(n);
        long long ans = 0;

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < i; ++j) {
                long long diff = static_cast<long long>(nums[i]) - nums[j];

                auto it = dp[j].find(diff);
                int countJ = (it != dp[j].end()) ? it->second : 0;

                ans += countJ;
                dp[i][diff] += countJ + 1;
            }
        }

        return static_cast<int>(ans);
    }
};