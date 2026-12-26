class Solution {
public:
    vector<int> dp;
    int minNumberOfCoin(vector<int>& coins, int amount) {
        if (amount < 0) {
            return INT_MAX-1;
        }

        if (dp[amount] != -1) {
            return dp[amount];
        }

        if (amount == 0) {
            return 0;
        }

        int best = INT_MAX-1;
        for (int i = coins.size()-1; i >= 0; i--) {
            best = min(best, 1 + minNumberOfCoin(coins, amount - coins[i]));
        }
        dp[amount] = best;
        return dp[amount];
    }

    int coinChange(vector<int>& coins, int amount) {
        dp.assign(amount+1, -1);
        int res = minNumberOfCoin(coins, amount);
        return res >= INT_MAX-1 ? -1 : res;
    }
};
