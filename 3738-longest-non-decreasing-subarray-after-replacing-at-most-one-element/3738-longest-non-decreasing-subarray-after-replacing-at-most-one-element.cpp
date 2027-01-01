class Solution {
public:
    int longestSubarray(vector<int>& nums) {

        int n = nums.size();

        vector<int> left(n, 1);
        vector<int> right(n, 1);

        int ans = 1;

        // Calculate longest non-decreasing subarray
        // ending at each index
        for (int i = 1; i < n; i++) {

            if (nums[i] >= nums[i - 1]) {
                left[i] = left[i - 1] + 1;
            }
        }

        // Calculate longest non-decreasing subarray
        // starting at each index
        for (int i = n - 2; i >= 0; i--) {

            if (nums[i] <= nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        for (int i = 0; i < n; i++) {

            // Case 1: No replacement
            ans = max(ans, left[i]);

            // Case 2: Extend left subarray
            if (i > 0) {
                ans = max(ans, left[i - 1] + 1);
            }

            // Case 3: Extend right subarray
            if (i < n - 1) {
                ans = max(ans, right[i + 1] + 1);
            }

            // Case 4: Combine both subarrays
            if (i > 0 && i < n - 1 &&
                nums[i - 1] <= nums[i + 1]) {

                ans = max(ans, left[i - 1] + 1
                               + right[i + 1]);
            }
        }

        return ans;
    }
};