class Solution {
public:
    int minMoves(vector<int>& nums) {
       int maxi = INT_MIN;
       for(int i=0;i<nums.size();i++){
        maxi = max(maxi,nums[i]);
        } 
        int sum = 0;
       for(int i=0;i<nums.size();i++){
        sum+=(maxi-nums[i]);
       }
       return sum;
    }
};