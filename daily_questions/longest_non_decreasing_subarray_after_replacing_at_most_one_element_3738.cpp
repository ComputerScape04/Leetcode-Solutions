class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        
        vector<int> p(n); // longest subarray ending at index i
        vector<int> s(n); // longest subarray starting at index i

        p[0] = 1;
        for (int i = 1; i < n; i++) {
            if (nums[i] >= nums[i-1]) {
                p[i] = p[i-1] + 1;
            }
            else {
                p[i] = 1;
            }
        }

        s[n-1] = 1;
        for (int i = n-2; i >= 0; i--) {
            if (nums[i] <= nums[i+1]) {
                s[i] = s[i+1] + 1;
            }
            else {
                s[i] = 1;
            }
        }

        int maxLen = 1;

        for (int i = 0; i < n; i++) {
            int longestEndingPrev = (i - 1) < 0 ? 0 : p[i-1];
            int longestStartingNext = (i + 1) == n ? 0 : s[i+1];
            int mergedSubarrayLen = (i-1 >= 0 && i+1 < n && nums[i-1] <= nums[i+1]) ? p[i-1] + s[i+1] : -1;
            maxLen = max(maxLen, 1 + max({longestEndingPrev, longestStartingNext, mergedSubarrayLen}));
        }

        return maxLen;
    }
};
