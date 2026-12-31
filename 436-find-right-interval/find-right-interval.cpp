class Solution {
public:
    vector<int> findRightInterval(vector<vector<int>>& intervals) {
        int n = static_cast<int>(intervals.size());
        vector<pair<int, int>> starts;
        starts.reserve(n);

        for (int i = 0; i < n; ++i) {
            starts.emplace_back(intervals[i][0], i);
        }

        sort(starts.begin(), starts.end(),
             [](const pair<int, int>& a, const pair<int, int>& b) {
                 return a.first < b.first;
             });

        vector<int> result(n, -1);
        for (int i = 0; i < n; ++i) {
            int endVal = intervals[i][1];
            auto it = lower_bound(starts.begin(), starts.end(), endVal,
                                  [](const pair<int, int>& entry, int target) {
                                      return entry.first < target;
                                  });
            if (it != starts.end()) {
                result[i] = it->second;
            }
        }

        return result;
    }
};