class Solution {
public:
    unordered_set<string> dp;

    bool solve(string &s1, string &s2, int i, int j, int diff) {
        string key = to_string(i) + "," + to_string(j) + "," + to_string(diff);

        if (dp.count(key)) return false;

        if (i == s1.size() && j == s2.size()) {
            return diff == 0;
        }

        dp.insert(key);

        // Digits in s1
        if (i < s1.size() && isdigit(s1[i])) {
            int num = 0;

            for (int k = i; k < s1.size() && k < i + 3 && isdigit(s1[k]); k++) {
                num = num * 10 + (s1[k] - '0');

                if (solve(s1, s2, k + 1, j, diff + num))
                    return true;
            }
        }

        // Digits in s2
        if (j < s2.size() && isdigit(s2[j])) {
            int num = 0;

            for (int k = j; k < s2.size() && k < j + 3 && isdigit(s2[k]); k++) {
                num = num * 10 + (s2[k] - '0');

                if (solve(s1, s2, i, k + 1, diff - num))
                    return true;
            }
        }

        // Extra characters in s1
        if (diff > 0 && j < s2.size() && islower(s2[j])) {
            if (solve(s1, s2, i, j + 1, diff - 1))
                return true;
        }

        // Extra characters in s2
        if (diff < 0 && i < s1.size() && islower(s1[i])) {
            if (solve(s1, s2, i + 1, j, diff + 1))
                return true;
        }

        // Matching characters
        if (diff == 0 && i < s1.size() && j < s2.size() &&
            islower(s1[i]) && islower(s2[j]) && s1[i] == s2[j]) {
            return solve(s1, s2, i + 1, j + 1, 0);
        }

        return false;
    }

    bool possiblyEquals(string s1, string s2) {
        dp.clear();
        return solve(s1, s2, 0, 0, 0);
    }
};