class Solution {
public:
    int f(vector<int>& dp, int n) {
        if (n == 0 || n == 1) {
            return dp[n] = n;
        }
        // use the cache
        if (dp[n] != -1) {
            return dp[n];
        }
        // cache the result
        return dp[n] = f(dp, n-1) + f(dp, n-2);
    }

    int fib(int n) {
        vector<int> dp(n+1, -1);
        return f(dp, n);
    }
};
