class Solution {
public:
    string decodeString(string s) {
        stack<int> countStack;
        stack<string> strStack;
        string curr;
        int k = 0;

        for (char c : s) {
            if (isdigit(static_cast<unsigned char>(c))) {
                k = k * 10 + (c - '0');
            } else if (c == '[') {
                countStack.push(k);
                strStack.push(curr);
                k = 0;
                curr.clear();
            } else if (c == ']') {
                int repeat = countStack.top();
                countStack.pop();

                string prev = strStack.top();
                strStack.pop();

                prev.reserve(prev.size() + curr.size() * static_cast<size_t>(repeat));
                for (int i = 0; i < repeat; ++i) {
                    prev += curr;
                }
                curr = std::move(prev);
            } else {
                curr.push_back(c);
            }
        }

        return curr;
    }
};