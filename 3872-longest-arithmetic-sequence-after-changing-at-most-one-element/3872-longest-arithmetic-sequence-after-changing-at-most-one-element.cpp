class Solution {
public:
    int longestArithmetic(vector<int>& nums) {

        int n = nums.size();

        vector<int> left(n, 1);
        vector<int> right(n, 1);

        left[1] = 2;
        right[n - 2] = 2;

        int ans = 2;

        // Calculate left DP
        for (int i = 2; i < n; i++) {

            if (nums[i] - nums[i - 1] ==
                nums[i - 1] - nums[i - 2]) {

                left[i] = left[i - 1] + 1;
            }
            else {
                left[i] = 2;
            }
        }

        // Calculate right DP
        for (int i = n - 3; i >= 0; i--) {

            if (nums[i + 1] - nums[i] ==
                nums[i + 2] - nums[i + 1]) {

                right[i] = right[i + 1] + 1;
            }
            else {
                right[i] = 2;
            }
        }

        // Try replacing every element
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

            // Case 4: Combine both sides
            if (i > 0 && i < n - 1) {

                int diff = nums[i + 1] - nums[i - 1];

                // Replacement must be an integer
                if (diff % 2 != 0)
                    continue;

                int d = diff / 2;

                int l = 1;
                int r = 1;

                // Check compatibility of left side
                if (i >= 2 &&
                    nums[i - 1] - nums[i - 2] == d) {

                    l = left[i - 1];
                }

                // Check compatibility of right side
                if (i + 2 < n &&
                    nums[i + 2] - nums[i + 1] == d) {

                    r = right[i + 1];
                }

                ans = max(ans, l + 1 + r);
            }
        }

        return ans;
    }
};