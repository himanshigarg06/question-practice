class Solution {
public:

    void solve(vector<int>& nums, vector<int>& temp,
               vector<vector<int>>& ans, vector<int>& used) {

        // If all elements are selected
        if (temp.size() == nums.size()) {
            ans.push_back(temp);
            return;
        }

        for (int i = 0; i < nums.size(); i++) {

            // Skip already used elements
            if (used[i] == 1) {
                continue;
            }

            // Choose the element
            temp.push_back(nums[i]);
            used[i] = 1;

            // Recursive call
            solve(nums, temp, ans, used);

            // Backtrack
            temp.pop_back();
            used[i] = 0;
        }
    }

    vector<vector<int>> permute(vector<int>& nums) {

        vector<vector<int>> ans;
        vector<int> temp;
        vector<int> used(nums.size(), 0);

        solve(nums, temp, ans, used);

        return ans;
    }
};
