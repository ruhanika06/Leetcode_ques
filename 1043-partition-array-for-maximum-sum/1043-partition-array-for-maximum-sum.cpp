class Solution {
public:
    int maxSumAfterPartitioning(vector<int>& arr, int k) {
        int n=arr.size();
        vector<int> dp(n+1,0);

        for(int i=n-1;i>=0;i--) {
            int maxi=0;

            for(int j=i;j<min(n,i+k);j++) {
                maxi=max(maxi,arr[j]);

                int len=j-i+1;

                dp[i]=max(dp[i],maxi*len+dp[j+1]);
            }
        }

        return dp[0];
    }
};