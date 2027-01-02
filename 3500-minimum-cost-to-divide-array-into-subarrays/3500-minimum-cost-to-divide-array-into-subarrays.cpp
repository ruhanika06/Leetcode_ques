class Solution {
public:
    long long minimumCost(vector<int>& nums,vector<int>& cost, int k) {

        int n = nums.size();

        vector<long long> prefixNums(n + 1, 0);
        vector<long long> prefixCost(n + 1, 0);

        // Calculate prefix sums
        for (int i = 0; i < n; i++) {
            prefixNums[i + 1] = prefixNums[i] + nums[i];
            prefixCost[i + 1] = prefixCost[i] + cost[i];
        }

        vector<long long> dp(n + 1, LLONG_MAX);

        dp[0] = 0;

        // Consider the first i elements
        for (int i = 1; i <= n; i++) {

            // Try every possible starting index
            // of the last partition
            for (int j = 0; j < i; j++) {

                long long baseCost =
                    prefixNums[i] *
                    (prefixCost[i] - prefixCost[j]);

                long long extraCost =
                    1LL * k *
                    (prefixCost[n] - prefixCost[j]);

                dp[i] = min(dp[i],
                            dp[j] + baseCost + extraCost);
            }
        }

        return dp[n];
    }
};