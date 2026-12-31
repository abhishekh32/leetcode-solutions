class Solution {
public:
    int maxProfit(int k, vector<int>& prices) {
        int n = static_cast<int>(prices.size());
        if (n <= 1 || k == 0) return 0;

        // Unlimited-transactions greedy shortcut
        if (k >= n / 2) {
            int profit = 0;
            for (int i = 1; i < n; ++i) {
                if (prices[i] > prices[i - 1]) {
                    profit += prices[i] - prices[i - 1];
                }
            }
            return profit;
        }

        const int NEG_INF = -1e9;
        vector<int> buy(k + 1, NEG_INF);
        vector<int> sell(k + 1, 0);

        for (int price : prices) {
            for (int t = 1; t <= k; ++t) {
                buy[t] = max(buy[t], sell[t - 1] - price);
                sell[t] = max(sell[t], buy[t] + price);
            }
        }

        return sell[k];
    }
};