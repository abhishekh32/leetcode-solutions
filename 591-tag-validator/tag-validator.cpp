class Solution {
private:
    bool isValidTagName(const string& name) {
        if (name.size() < 1 || name.size() > 9) return false;
        for (char c : name) {
            if (c < 'A' || c > 'Z') return false;
        }
        return true;
    }

public:
    bool isValid(string code) {
        int n = static_cast<int>(code.size());
        vector<string> stk;
        bool seenRoot = false;

        int i = 0;
        while (i < n) {
            if (i > 0 && stk.empty()) {
                // Already closed the outer root tag; no trailing characters or second root allowed.
                return false;
            }

            if (code.compare(i, 9, "<![CDATA[") == 0) {
                if (stk.empty()) return false;
                auto closePos = code.find("]]>", i + 9);
                if (closePos == string::npos) return false;
                i = static_cast<int>(closePos) + 3;
            } else if (code.compare(i, 2, "</") == 0) {
                auto closePos = code.find('>', i + 2);
                if (closePos == string::npos) return false;

                string tag = code.substr(i + 2, closePos - (i + 2));
                if (!isValidTagName(tag) || stk.empty() || stk.back() != tag) {
                    return false;
                }
                stk.pop_back();
                seenRoot = true;
                i = static_cast<int>(closePos) + 1;
            } else if (code[i] == '<') {
                auto closePos = code.find('>', i + 1);
                if (closePos == string::npos) return false;

                string tag = code.substr(i + 1, closePos - (i + 1));
                if (!isValidTagName(tag)) return false;

                stk.push_back(tag);
                i = static_cast<int>(closePos) + 1;
            } else {
                if (stk.empty()) return false;
                ++i;
            }
        }

        return seenRoot && stk.empty();
    }
};