class Solution {
public:
    int evalRPN(vector<string>& tokens) {
        stack<long long> stk;

        for (const string& token : tokens) {
            if (token == "+" || token == "-" || token == "*" || token == "/") {
                long long b = stk.top();
                stk.pop();
                long long a = stk.top();
                stk.pop();

                if (token == "+") {
                    stk.push(a + b);
                } else if (token == "-") {
                    stk.push(a - b);
                } else if (token == "*") {
                    stk.push(a * b);
                } else {
                    stk.push(a / b); // truncates toward zero in C++
                }
            } else {
                stk.push(stoll(token));
            }
        }

        return static_cast<int>(stk.top());
    }
};