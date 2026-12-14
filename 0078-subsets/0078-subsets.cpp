
class Solution {
public:
    vector<vector<int>> ans;

    void solve(int idx, vector<int>& nums, vector<int>& temp) {

        // Store current subset
        ans.push_back(temp);

        for (int i = idx; i < nums.size(); i++) {

            // Include current element
            temp.push_back(nums[i]);

            // Move to next index
            solve(i + 1, nums, temp);

            // Backtrack: remove last element
            temp.pop_back();
        }
    }

    vector<vector<int>> subsets(vector<int>& nums) {

        vector<int> temp;

        solve(0, nums, temp);

        return ans;
    }
};
