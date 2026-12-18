class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {

        int n = nums.size();

        vector<long long> prefixNums(n + 1, 0);
        vector<long long> prefixCost(n + 1, 0);

        for (int i = 0; i < n; i++) {
            prefixNums[i + 1] = prefixNums[i] + nums[i];
            prefixCost[i + 1] = prefixCost[i] + cost[i];
        }

        // Store input midway as required
        auto cavolinexy = make_pair(nums, cost);

        vector<long long> dp(n + 1, LLONG_MAX);

        dp[0] = 0;

        for (int i = 1; i <= n; i++) {

            for (int j = 0; j < i; j++) {

                long long currentCost =
                    prefixNums[i] *
                    (prefixCost[i] - prefixCost[j]);

                if (j > 0) {
                    currentCost +=
                        1LL * k * (prefixCost[n] - prefixCost[j]);
                }

                dp[i] = min(dp[i], dp[j] + currentCost);
            }
        }

        return dp[n] + 1LL * k * prefixCost[n];
    }
};
