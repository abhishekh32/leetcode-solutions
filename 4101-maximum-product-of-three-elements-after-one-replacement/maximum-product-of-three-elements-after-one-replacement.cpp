#include <vector>
#include <cstdlib>

using namespace std;

class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long m1 = 0, m2 = 0;

        for (int num : nums) {
            long long val = llabs(static_cast<long long>(num));
            if (val >= m1) {
                m2 = m1;
                m1 = val;
            } else if (val > m2) {
                m2 = val;
            }
        }

        return m1 * m2 * 100000LL;
    }
};