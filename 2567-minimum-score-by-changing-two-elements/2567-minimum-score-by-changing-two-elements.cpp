class Solution {
public:
    int minimizeSum(vector<int>& nums) {
        int n = nums.size();

        // If n <= 3, we can change all elements to the same value
        // or make all remaining elements equal, so answer is 0
        if (n <= 3) return 0;

        // Sort the array to bring smallest and largest elements together
        sort(nums.begin(), nums.end());

        // Case 1: Change the two smallest elements
        int case1 = nums[n-1] - nums[2];

        // Case 2: Change the smallest and largest elements
        int case2 = nums[n-2] - nums[1];

        // Case 3: Change the two largest elements
        int case3 = nums[n-3] - nums[0];

        // Return the minimum possible maximum difference
        // Minimum difference can always be made 0 by making two elements equal
        return min({case1, case2, case3});
    }
};