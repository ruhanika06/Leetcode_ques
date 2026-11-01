
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int n = prices.size();

        int aheadBuy = 0;
        int aheadSell = 0;
        int ahead2Buy = 0;

        for (int i = n - 1; i >= 0; i--) {

            int currBuy = max(
                -prices[i] + aheadSell,
                aheadBuy
            );

            int currSell = max(
                prices[i] + ahead2Buy,
                aheadSell
            );

            ahead2Buy = aheadBuy;
            aheadBuy = currBuy;
            aheadSell = currSell;
        }

        return aheadBuy;
    }
};
