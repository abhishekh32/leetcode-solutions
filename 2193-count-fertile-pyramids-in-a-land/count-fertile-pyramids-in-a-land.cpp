#include <vector>
#include <algorithm>

using namespace std;

class Solution {
private:
    int countUpright(vector<vector<int>> dp) {
        int m = static_cast<int>(dp.size());
        int n = static_cast<int>(dp[0].size());
        int total = 0;

        for (int r = m - 2; r >= 0; --r) {
            for (int c = 1; c < n - 1; ++c) {
                if (dp[r][c] == 1) {
                    dp[r][c] = 1 + min({dp[r + 1][c - 1], dp[r + 1][c], dp[r + 1][c + 1]});
                    total += dp[r][c] - 1;
                }
            }
        }
        return total;
    }

public:
    int countPyramids(vector<vector<int>>& grid) {
        int upright = countUpright(grid);
        reverse(grid.begin(), grid.end());
        int inverse = countUpright(grid);
        return upright + inverse;
    }
};