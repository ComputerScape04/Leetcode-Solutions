class Solution {
public:
    vector<int> dp = vector<int>(101, -1);
    int theft(vector<int>& nums, int index) {
        if (index >= nums.size())
            return 0;
        if (dp[index] != -1)
            return dp[index];
        return dp[index] = max(nums[index] + theft(nums, index+2), theft(nums, index + 1));
    }

    int rob(vector<int>& nums) {
        return theft(nums, 0);
    }
};
