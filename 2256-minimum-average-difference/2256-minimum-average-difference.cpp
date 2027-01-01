class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();

        long long totalSum = 0;
        long long prefixSum = 0;
        long long minDiff = LLONG_MAX;

        int ans = 0;

        // Calculate total sum
        for (int num : nums) {
            totalSum += num;
        }

        for (int i = 0; i < n; i++) {

            // Update prefix sum
            prefixSum += nums[i];

            // Calculate left average
            long long leftAvg = prefixSum / (i + 1);

            // Calculate right average
            long long rightAvg = 0;

            if (i != n - 1) {
                rightAvg = (totalSum - prefixSum) / (n - i - 1);
            }

            // Calculate absolute difference
            long long diff = abs(leftAvg - rightAvg);

            // Update minimum difference
            if (diff < minDiff) {
                minDiff = diff;
                ans = i;
            }
        }

        return ans;
    }
};