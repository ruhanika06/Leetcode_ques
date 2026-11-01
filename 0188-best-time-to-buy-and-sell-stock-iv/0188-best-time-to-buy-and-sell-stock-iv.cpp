
class Solution {
public:
    int maxProfit(int k, vector<int>& prices) {
        int n = prices.size();

        vector<vector<int>> prev(k + 1, vector<int>(2, 0));
        vector<vector<int>> curr(k + 1, vector<int>(2, 0));

        for (int i = n - 1; i >= 0; i--) {

            for (int t = 1; t <= k; t++) {

                // Can buy
                curr[t][1] = max(
                    -prices[i] + prev[t][0],
                    prev[t][1]
                );

                // Can sell
                curr[t][0] = max(
                    prices[i] + prev[t - 1][1],
                    prev[t][0]
                );
            }

            prev = curr;
        }

        return prev[k][1];
    }
};
