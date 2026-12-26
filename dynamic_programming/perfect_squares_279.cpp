class Solution {
public:
    vector<int> quantity;

    int minNumberOfSquare(int n) {
        if (n < 0) {
            return INT_MAX-1;
        }

        if (quantity[n] != -1) {
            return quantity[n];
        }

        if (n == 0) {
            return 0;
        }

        int best = INT_MAX-1;
        for (int i = 1; i*i <= n; i++) {
            best = min(best, 1 + minNumberOfSquare(n - i*i));
        }

        quantity[n] = best;
        return quantity[n];
    }

    int numSquares(int n) {
        quantity.assign(n+1, -1);
        return minNumberOfSquare(n);
    }
};
