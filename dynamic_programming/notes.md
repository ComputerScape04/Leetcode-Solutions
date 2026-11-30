# Dynamic Programming

## Signals
- Problem asks for optimal value (min/max), count of ways, or boolean feasibility across overlapping subproblems.
- Greedy choices fail because local optimums can block better global combinations later.
- State depends on two or more dimensions (e.g., index + remaining capacity, two string indices `(i, j)`, or row/column `(r, c)`).

## Useful Observations
- **Define the State Clearly First**: State what `dp[i][j]` represents in plain English (e.g., "answer for prefix `s[0..i-1]` and `t[0..j-1]`") before writing any transitions.
- **Space Compression (2D $\to$ 1D)**: When row `i` only depends on row `i - 1`, roll a single 1D array. Iterate forward when transitions use the current row (unbounded), or **backward** when transitions use the previous row (0/1).
- **In-Place Pascal / Grid Updates**: Updating a 1D row from right to left (`for (int j = i; j >= 1; j--) row[j] += row[j - 1]`) avoids overwriting values still needed for the current row.
- **Top-Down Memoization for Sparse States**: If not all `(i, j)` states are reachable, recursion + memoization avoids computing unnecessary table entries.

## Key Variations
- **2D Grid / Triangle DP**: Path sums, unique paths, Pascal's triangle (`dp[r][c] = dp[r-1][c-1] + dp[r-1][c]`).
- **Two-Sequence / String DP**: LCS, Edit Distance, Is Subsequence (`dp[i][j]` comparing `s[i-1]` and `t[j-1]`).
- **0/1 & Unbounded Knapsack**: Subset sum, partition equal subset sum, coin change (iterate capacity backward vs. forward).
- **Interval / State-Machine DP**: Stock buy/sell with cooldown or fee, burst balloons (`dp[l][r]`).

## Code Skeleton
```cpp
// Space-Optimized 2D DP (e.g., Pascal's Triangle II / 1D Rolling Row)
vector<int> getRow(int rowIndex) {
    vector<int> row(rowIndex + 1, 0);
    row[0] = 1;
    for (int i = 1; i <= rowIndex; i++) {
        // Iterate right-to-left so row[j - 1] still holds the previous row's value
        for (int j = i; j >= 1; j--) {
            row[j] += row[j - 1];
        }
    }
    return row;
}
```

## Traps
- **Overwriting Needed Previous-Row Values**: Iterating left-to-right in a compressed 1D DP when `dp[j]` depends on `dp[j - 1]` from the *previous* row corrupts the state.
- **Off-by-One Base Cases**: Using size `n + 1` (1-indexed DP where `0` represents the empty prefix) eliminates most boundary `if` checks.
- **Integer Overflow in Counting/Min-Cost**: Use `long long` for large counts or a safe sentinel (`1e9`, not `INT_MAX`) for impossible states before adding `+ 1`.
