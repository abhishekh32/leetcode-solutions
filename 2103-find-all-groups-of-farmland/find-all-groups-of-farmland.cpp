#include <vector>

using namespace std;

class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int m = static_cast<int>(land.size());
        int n = static_cast<int>(land[0].size());
        vector<vector<int>> res;

        for (int r1 = 0; r1 < m; ++r1) {
            for (int c1 = 0; c1 < n; ++c1) {
                if (land[r1][c1] == 0) continue;
                if ((r1 > 0 && land[r1 - 1][c1] == 1) ||
                    (c1 > 0 && land[r1][c1 - 1] == 1)) {
                    continue;
                }

                int r2 = r1, c2 = c1;
                while (r2 + 1 < m && land[r2 + 1][c1] == 1) ++r2;
                while (c2 + 1 < n && land[r1][c2 + 1] == 1) ++c2;

                res.push_back({r1, c1, r2, c2});
            }
        }

        return res;
    }
};