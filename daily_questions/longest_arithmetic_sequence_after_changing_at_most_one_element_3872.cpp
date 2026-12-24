class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        
        vector<int> left(n); // longest arithmetic subarray ending at i
        vector<int> right(n); // longest arithmetic subarray starting at i
        
        left[0] = 1;
        left[1] = 2;
        right[n-1] = 1;
        right[n-2] = 2;

        for (int i = 2; i < n; i++) {
            left[i] = (nums[i-1] - nums[i-2] == nums[i] - nums[i-1]) ? left[i-1] + 1 : 2;
        }
        for (int i = n-3; i >= 0; i--) {
            right[i] = (nums[i+2] - nums[i+1] == nums[i+1] - nums[i]) ? right[i+1] + 1 : 2;
        }

        int maxLen = 2;
        for (int i = 0; i < n; i++) {
            if (i > 0) maxLen = max(maxLen, left[i - 1] + 1);
            if (i + 1 < n) maxLen = max(maxLen, right[i + 1] + 1);

            if (i > 0 && i+1 < n) {
                int diff = nums[i+1] - nums[i-1];
                if (diff % 2 == 0) {
                    int d = diff / 2;
                    int l = (i >= 2 && (nums[i-1] - nums[i-2] == d)) ? left[i-1] : 1;
                    int r = (i < n-2 && (nums[i+2] - nums[i+1] == d)) ? right[i+1] : 1;
                    maxLen = max(maxLen, l + r + 1);
                }
            }
        }

        return maxLen;
    }
};
