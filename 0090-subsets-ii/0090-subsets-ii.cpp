class Solution {
public:
    vector<vector<int>> ans;

    void solve(int idx, vector<int>& nums, vector<int>& temp) {

        // Store current subset
        ans.push_back(temp);

        for (int i = idx; i < nums.size(); i++) {

            // Skip duplicate elements at same level
            if (i > idx && nums[i] == nums[i - 1]) {
                continue;
            }

            // Include current element
            temp.push_back(nums[i]);

            // Recursive call
            solve(i + 1, nums, temp);

            // Backtracking
            temp.pop_back();
        }
    }

    vector<vector<int>> subsetsWithDup(vector<int>& nums) {

        sort(nums.begin(), nums.end());

        vector<int> temp;

        solve(0, nums, temp);

        return ans;
    }
};
