class Solution {
public:
    int lis(vector<int>& nums, vector<int>& memo, int index) {
        for (int i = index+1; i < nums.size(); i++) {
            if (nums[index] < nums[i]) {
                memo[index] = max(memo[index], 1 + memo[i]);
            }
        }

        return memo[index];
    }

    int lengthOfLIS(vector<int>& nums) {
        int n = nums.size();
        vector<int> memo(nums.size(), 1);
        memo[n-1] = 1;

        int res = 1;
        for (int i = n-2; i >= 0; i--) {
            res = max(res, lis(nums, memo, i));
        }

        return res;
    }
};
