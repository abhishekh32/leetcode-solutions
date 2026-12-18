class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = static_cast<int>(nums.size());
        vector<long long> prefNums(n + 1, 0);
        vector<long long> prefCost(n + 1, 0);

        for (int i = 0; i < n; ++i) {
            prefNums[i + 1] = prefNums[i] + nums[i];
            prefCost[i + 1] = prefCost[i] + cost[i];
        }

        const long long INF = 4e18;
        vector<long long> dp(n + 1, INF);
        dp[0] = 0;
        long long totalCost = prefCost[n];

        for (int i = 1; i <= n; ++i) {
            for (int j = 0; j < i; ++j) {
                long long subCost = prefCost[i] - prefCost[j];
                long long suffixCost = totalCost - prefCost[j];
                long long candidate = dp[j] + prefNums[i] * subCost + static_cast<long long>(k) * suffixCost;
                dp[i] = min(dp[i], candidate);
            }
        }

        return dp[n];
    }
};