class Solution {
public:
    vector<vector<int>> ans;

    void solve(int idx, vector<int>& candidates,
               int target, vector<int>& temp) {

        // Target achieved
        if (target == 0) {
            ans.push_back(temp);
            return;
        }

        // Try all possible elements
        for (int i = idx; i < candidates.size(); i++) {

            // If number is greater than target, skip it
            if (candidates[i] > target) {
                continue;
            }

            // Pick the element
            temp.push_back(candidates[i]);

            // Same index because we can reuse elements
            solve(i, candidates, target - candidates[i], temp);

            // Backtracking
            temp.pop_back();
        }
    }

    vector<vector<int>> combinationSum(vector<int>& candidates,
                                       int target) {

        sort(candidates.begin(), candidates.end());

        vector<int> temp;

        solve(0, candidates, target, temp);

        return ans;
    }
};
