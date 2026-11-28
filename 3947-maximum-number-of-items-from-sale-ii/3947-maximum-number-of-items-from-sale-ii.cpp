
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        int maxF = 0, minP = INT_MAX;

        // Find maximum factor and minimum price
        for (auto &x : items) {
            maxF = max(maxF, x[0]);
            minP = min(minP, x[1]);
        }

        // Count frequency of factors
        vector<int> freq(maxF + 1, 0);

        for (auto &x : items) {
            freq[x[0]]++;
        }

        // Calculate free-copy opportunities
        vector<int> gifts(maxF + 1, 0);

        for (int i = 1; i <= maxF; i++) {
            for (int j = i; j <= maxF; j += i) {
                gifts[i] += freq[j];
            }
            gifts[i]--; 
        }

        // Sort by price
        sort(items.begin(), items.end(),
             [](const vector<int>& a, const vector<int>& b) {
                 return a[1] < b[1];
             });

        long long ans = 0;
        long long remaining = budget;

        // First purchase items that provide free copies
        for (auto &x : items) {
            int factor = x[0];
            int price = x[1];

            // Include equal-price items also
            if (price > 2LL * minP)
                break;

            long long canBuy = min(
                (long long)gifts[factor],
                remaining / price
            );

            ans += 2 * canBuy;
            remaining -= canBuy * price;
        }

        // Buy remaining cheapest items
        ans += remaining / minP;

        return (int)ans;
    }
};
