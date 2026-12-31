#include <map>
#include <vector>
using namespace std;

class SummaryRanges {
private:
    map<int, int> intervals; // start -> end

public:
    SummaryRanges() = default;

    void addNum(int value) {
        auto nextIt = intervals.upper_bound(value);
        bool mergePrev = false;
        map<int, int>::iterator prevIt = intervals.end();

        if (nextIt != intervals.begin()) {
            prevIt = prev(nextIt);
            if (prevIt->second >= value) {
                return; // Already inside an existing interval
            }
            if (prevIt->second + 1 == value) {
                mergePrev = true;
            }
        }

        bool mergeNext = (nextIt != intervals.end() && nextIt->first == value + 1);

        if (mergePrev && mergeNext) {
            prevIt->second = nextIt->second;
            intervals.erase(nextIt);
        } else if (mergePrev) {
            prevIt->second = value;
        } else if (mergeNext) {
            int endVal = nextIt->second;
            intervals.erase(nextIt);
            intervals[value] = endVal;
        } else {
            intervals[value] = value;
        }
    }

    vector<vector<int>> getIntervals() {
        vector<vector<int>> result;
        result.reserve(intervals.size());
        for (const auto& [start, end] : intervals) {
            result.push_back({start, end});
        }
        return result;
    }
};