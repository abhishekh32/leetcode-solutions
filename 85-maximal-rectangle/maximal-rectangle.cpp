class Solution {
private:
    int largestRectangleInHistogram(const vector<int>& heights) {
        int n = static_cast<int>(heights.size());
        vector<int> stk;
        stk.reserve(n);
        int maxArea = 0;

        for (int i = 0; i <= n; ++i) {
            int currHeight = (i == n) ? 0 : heights[i];
            while (!stk.empty() && heights[stk.back()] >= currHeight) {
                int h = heights[stk.back()];
                stk.pop_back();
                int width = stk.empty() ? i : (i - stk.back() - 1);
                maxArea = max(maxArea, h * width);
            }
            stk.push_back(i);
        }

        return maxArea;
    }

public:
    int maximalRectangle(vector<vector<char>>& matrix) {
        if (matrix.empty() || matrix[0].empty()) return 0;

        int rows = static_cast<int>(matrix.size());
        int cols = static_cast<int>(matrix[0].size());
        vector<int> heights(cols, 0);
        int best = 0;

        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (matrix[r][c] == '1') {
                    ++heights[c];
                } else {
                    heights[c] = 0;
                }
            }
            best = max(best, largestRectangleInHistogram(heights));
        }

        return best;
    }
};