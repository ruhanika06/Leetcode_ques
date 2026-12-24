#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        // Count of each factor in items
        vector<int> freq(n + 1, 0);
        int cheapest_price = INT_MAX;

        for (auto& vec : items) {
            int f = vec[0];
            int p = vec[1];

            freq[f]++;
            cheapest_price = min(cheapest_price, p);
        }

        // factorSum[f] = number of items having a factor
        // that is a multiple of f (including f itself)
        vector<int> factorSum(n + 1, 0);

        // f -> f, 2f, 3f, ...
        for (int f = 1; f <= n; f++) {
            for (int k = f; k <= n; k += f) {
                factorSum[f] += freq[k];
            }
        }

        // Store items which can give 2 copies
        // Ensure that their price < 2 * cheapest_price
        // Later sort on the basis of price, cheapest first
        vector<pair<int, int>> units;

        for (auto& vec : items) {
            int f = vec[0];
            int p = vec[1];

            // Exclude the item itself
            int cnt = factorSum[f] - 1;

            if (cnt > 0 && p < 2LL * cheapest_price)
                units.push_back({p, cnt});
        }

        sort(begin(units), end(units));

        int result = 0;

        for (auto& [price, factorCount] : units) {
            int k = min(factorCount, budget / price);

            budget -= k * price;

            // Each item creates 2 copies for us
            result += 2 * k;
        }

        // Buy cheapest item with remaining budget
        result += budget / cheapest_price;

        return result;
    }
};