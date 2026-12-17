#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    string multiply(string num1, string num2) {
        if (num1 == "0" || num2 == "0") return "0";

        int m = static_cast<int>(num1.size());
        int n = static_cast<int>(num2.size());
        vector<int> pos(m + n, 0);

        for (int i = m - 1; i >= 0; --i) {
            for (int j = n - 1; j >= 0; --j) {
                int mul = (num1[i] - '0') * (num2[j] - '0');
                int sum = mul + pos[i + j + 1];

                pos[i + j + 1] = sum % 10;
                pos[i + j] += sum / 10;
            }
        }

        string res;
        res.reserve(m + n);
        for (int digit : pos) {
            if (!(res.empty() && digit == 0)) {
                res.push_back(static_cast<char>('0' + digit));
            }
        }

        return res.empty() ? "0" : res;
    }
};