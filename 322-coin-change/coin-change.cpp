#include <algorithm>
#include <vector>
using namespace std;

class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        const int INF = amount + 1;
        vector<int> dp(amount + 1, INF);
        dp[0] = 0;

        for (int coin : coins) {
            // Skip coins larger than amount; also guards against int overflow on (long long) coin
            if (coin > amount) {
                continue;
            }
            for (int x = coin; x <= amount; ++x) {
                dp[x] = min(dp[x], dp[x - coin] + 1);
            }
        }

        return dp[amount] == INF ? -1 : dp[amount];
    }
};