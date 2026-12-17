class Solution {
public:
    int maxProduct(vector<int>& nums) {
        long long curMax = nums[0];
        long long curMin = nums[0];
        long long ans = nums[0];

        for (size_t i = 1; i < nums.size(); ++i) {
            long long x = nums[i];
            if (x < 0) {
                swap(curMax, curMin);
            }
            curMax = max(x, curMax * x);
            curMin = min(x, curMin * x);
            ans = max(ans, curMax);
        }

        return static_cast<int>(ans);
    }
};