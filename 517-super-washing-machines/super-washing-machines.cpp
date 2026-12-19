class Solution {
public:
    int findMinMoves(vector<int>& machines) {
        int n = static_cast<int>(machines.size());
        long long total = 0;
        for (int m : machines) {
            total += m;
        }

        if (total % n != 0) {
            return -1;
        }

        long long target = total / n;
        long long balance = 0;
        long long ans = 0;

        for (int m : machines) {
            long long diff = m - target;
            balance += diff;
            ans = max({ans, llabs(balance), diff});
        }

        return static_cast<int>(ans);
    }
};