class Solution {
public:

    bool isPalindrome(string s, int start, int end) {

        while (start < end) {

            if (s[start] != s[end]) {
                return false;
            }

            start++;
            end--;
        }

        return true;
    }

    void solve(string s, int index, vector<string>& temp,
               vector<vector<string>>& ans) {

        // Entire string has been partitioned
        if (index == s.size()) {
            ans.push_back(temp);
            return;
        }

        // Try every possible substring
        for (int i = index; i < s.size(); i++) {

            if (isPalindrome(s, index, i)) {

                // Choose
                temp.push_back(s.substr(index, i - index + 1));

                // Explore remaining string
                solve(s, i + 1, temp, ans);

                // Backtrack
                temp.pop_back();
            }
        }
    }

    vector<vector<string>> partition(string s) {

        vector<vector<string>> ans;
        vector<string> temp;

        solve(s, 0, temp, ans);

        return ans;
    }
};
