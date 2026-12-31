#include <array>
#include <vector>
using namespace std;

class Solution {
public:
    vector<int> intersection(vector<int>& nums1, vector<int>& nums2) {
        array<uint8_t, 1001> seen{};
        for (int num : nums1) {
            seen[num] = 1;
        }

        vector<int> result;
        for (int num : nums2) {
            if (seen[num] == 1) {
                result.push_back(num);
                seen[num] = 2; // mark as already emitted
            }
        }

        return result;
    }
};