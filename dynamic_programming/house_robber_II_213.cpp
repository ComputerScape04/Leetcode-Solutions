class Solution {
public:
    int rob(vector<int>& nums) {
        int n = nums.size();
        vector<vector<int>> dp(n, vector<int>(2, -1));

        function<int(int, int)> theft = [&](int i, int firstTaken) -> int {
            if (i >= n) return 0;

            int& best = dp[i][firstTaken];
            if (best != -1) return best;

            best = theft(i+1, firstTaken);

            if (!(i == n-1 && firstTaken)) {
                best = max(best, nums[i] + theft(i+2, firstTaken || (i == 0)));
            }

            return best;
        };

        return theft(0, 0);
    }
};
