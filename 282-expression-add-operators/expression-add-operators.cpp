class Solution {
public:
    vector<string> ans;

    void backtrack(string& num, int target, int pos,
                   long long value, long long prev,
                   string expr) {
        if (pos == num.size()) {
            if (value == target) {
                ans.push_back(expr);
            }
            return;
        }

        for (int i = pos; i < num.size(); i++) {
            if (i > pos && num[pos] == '0') break;

            string part = num.substr(pos, i - pos + 1);
            long long curr = stoll(part);

            if (pos == 0) {
                backtrack(num, target, i + 1, curr, curr, part);
            } else {
                backtrack(num, target, i + 1,
                          value + curr, curr,
                          expr + "+" + part);

                backtrack(num, target, i + 1,
                          value - curr, -curr,
                          expr + "-" + part);

                backtrack(num, target, i + 1,
                          value - prev + prev * curr,
                          prev * curr,
                          expr + "*" + part);
            }
        }
    }

    vector<string> addOperators(string num, int target) {
        ans.clear();
        backtrack(num, target, 0, 0, 0, "");
        return ans;
    }
};