#include <functional>
#include <queue>
#include <tuple>
#include <vector>
using namespace std;

class Solution {
public:
    int nthSuperUglyNumber(int n, vector<int>& primes) {
        using Entry = tuple<long long, int, int>; // {candidate, primeIdx, dpIdx}
        priority_queue<Entry, vector<Entry>, greater<Entry>> pq;

        int m = static_cast<int>(primes.size());
        for (int j = 0; j < m; ++j) {
            pq.emplace(static_cast<long long>(primes[j]), j, 0);
        }

        vector<int> dp;
        dp.reserve(n);
        dp.push_back(1);

        while (static_cast<int>(dp.size()) < n) {
            auto [val, pIdx, dIdx] = pq.top();
            pq.pop();

            if (static_cast<int>(val) != dp.back()) {
                dp.push_back(static_cast<int>(val));
            }

            long long nextVal = static_cast<long long>(dp[dIdx + 1]) * primes[pIdx];
            pq.emplace(nextVal, pIdx, dIdx + 1);
        }

        return dp.back();
    }
};