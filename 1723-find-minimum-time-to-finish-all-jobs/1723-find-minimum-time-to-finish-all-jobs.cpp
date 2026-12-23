class Solution {
public:
    int ans = INT_MAX;

    void solve(int idx, vector<int>& jobs,
               vector<int>& workers, int k) {

        // All jobs have been assigned
        if (idx == jobs.size()) {
            int maxi = 0;

            for (int i = 0; i < k; i++) {
                maxi = max(maxi, workers[i]);
            }

            ans = min(ans, maxi);
            return;
        }

        // Try assigning current job to each worker
        for (int i = 0; i < k; i++) {

            workers[i] += jobs[idx];

            int maxi = *max_element(
                workers.begin(), workers.end()
            );

            // Branch and Bound pruning
            if (maxi < ans) {
                solve(idx + 1, jobs, workers, k);
            }

            // Backtrack
            workers[i] -= jobs[idx];

            // Avoid equivalent empty-worker choices
            if (workers[i] == 0) {
                break;
            }
        }
    }

    int minimumTimeRequired(vector<int>& jobs, int k) {
        vector<int> workers(k, 0);

        solve(0, jobs, workers, k);

        return ans;
    }
};