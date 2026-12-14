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

        for (int i = idx; i < candidates.size(); i++) {

            // Skip duplicate elements at same level
            if (i > idx && candidates[i] == candidates[i - 1]) {
                continue;
            }

            // If element is greater than target
            if (candidates[i] > target) {
                break;
            }

            // Pick the element
            temp.push_back(candidates[i]);

            // Move to next index (element used only once)
            solve(i + 1, candidates,
                  target - candidates[i], temp);

            // Backtracking
            temp.pop_back();
        }
    }

    vector<vector<int>> combinationSum2(vector<int>& candidates,
                                        int target) {

        sort(candidates.begin(), candidates.end());

        vector<int> temp;

        solve(0, candidates, target, temp);

        return ans;
    }
};
