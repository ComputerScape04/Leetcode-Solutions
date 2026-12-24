# Dynamic Programming

## Signals
- Problem asks for optimal value (min/max), count of ways, or boolean feasibility across overlapping subproblems.
- Greedy choices fail because local optimums can block better global combinations later.
- Constraints hint at the intended dimension: $N \le 20 \implies$ Bitmask DP ($2^N$); $N \le 500 \implies O(N^2)$ or $O(N^3)$ Interval/Partition DP; $N \le 1000 \implies O(N^2)$ 1D Partition or 2D DP; $N \le 10^5 \implies O(N)$ Linear/State-Machine DP.

## Useful Observations
- **Define the State Clearly First**: State what `dp[i]` or `dp[i][j]` means in plain English (e.g., *"min cost to partition `0..i-1`"*) before writing any transitions.
- **How to Find Transitions**: Ask *"What was the **very last decision** made to reach this state?"* (take/skip item, last cut `[l..r]`, match/delete char, step from left/top).
- **Space Compression (2D $\to$ 1D)**: When row `i` only depends on row `i - 1`, roll a single 1D array. Iterate **forward** for unbounded reuse, or **backward** for 0/1 single use.
- **Top-Down Memoization vs. Bottom-Up**: Start with recursion + memoization when dependencies are non-obvious (trees, intervals, sparse states); convert to bottom-up when you need space compression or want to avoid recursion overhead.

## DP Problem Types & How to Approach Them

### 1. 1D Linear DP
- **When:** Choices at index `i` depend only on a few recent indices (`i-1`, `i-2`, `i-k`).
- **State:** `dp[i]` = best answer for prefix `0..i` (or ending at `i`).
- **Approach:** Decide what happens at `i` (take vs. skip, or jump from `i-1, i-2, ...`).
- **Examples:** Climbing Stairs, House Robber.

### 2. Prefix + Suffix DP (Bidirectional)
- **When:** You can modify/remove **at most 1 element** (or split once) and want the best contiguous subarray/value.
- **State:** `left[i]` = best streak ending at `i`; `right[i]` = best streak starting at `i`.
- **Approach:** Compute `left` left-to-right, `right` right-to-left, then try modifying/splitting at each index `i` and bridging `left[i-1]` with `right[i+1]` in $O(1)$.
- **Examples:** Count Fertile Pyramids (2088), Longest Non-Decreasing / Arithmetic Subarray After 1 Change (3738, 3872).

### 3. Partition DP (Prefix Cuts)
- **When:** *"Divide/split an array or string into contiguous subarrays/substrings"* to minimize/maximize total cost or count valid splits.
- **State:** `dp[i]` = best answer for prefix `0..i-1` (or `dp[i][k]` = best answer using `k` parts for prefix `0..i-1`).
- **Approach:** Fix the **last cut** `[j..i-1]`:
  $$dp[i] = \min_{0 \le j < i} \big(dp[j] + \text{cost}(j, i-1)\big)$$
  Precompute `cost(j, i-1)` with prefix sums or a helper table so the inner transition is $O(1)$. If `k` (part count) makes it $O(N^3)$ when $N \le 1000$, look for an algebraic rewrite that pushes the `k` term onto the remaining suffix.
- **Examples:** Word Break, Palindrome Partitioning II, Minimum Changes to Make K Semi-Palindromes (2911), Min Cost to Divide Array (3500).

### 4. Knapsack (0/1 & Unbounded)
- **When:** Pick items with weights/values to reach a target sum or stay within capacity `W`.
- **State:** `dp[w]` (or `dp[i][w]`) = best value / ways / feasibility for capacity `w` using items `0..i-1`.
- **Approach:** For each item `x`, choose **skip** (`dp[w]`) or **take** (`dp[w - x] + val`).
  - **0/1 (use each item once):** loop `w` **backward** (`W` down to `x`).
  - **Unbounded (use unlimited times):** loop `w` **forward** (`x` up to `W`).
- **Examples:** Subset Sum, Partition Equal Subset Sum, Coin Change, Target Sum.

### 5. Two-Sequence / String DP
- **When:** Comparing, matching, or transforming two strings/arrays `s` and `t`.
- **State:** `dp[i][j]` = answer for `s[0..i-1]` and `t[0..j-1]`.
- **Approach:** Compare the last characters `s[i-1]` and `t[j-1]`:
  - If equal: inherit from `dp[i-1][j-1]` (+ 1 or 0).
  - If different: take best of advancing `i` (`dp[i-1][j]`), advancing `j` (`dp[i][j-1]`), or replacing (`dp[i-1][j-1]`).
- **Examples:** LCS, Edit Distance, Is Subsequence (392), Distinct Subsequences.

### 6. 2D Grid / Matrix DP
- **When:** Moving on a grid (usually right/down) or expanding shapes (squares, triangles, pyramids).
- **State:** `dp[r][c]` = best path/size ending or starting at `(r, c)`.
- **Approach:** Combine already-solved neighbor cells (e.g., `dp[r-1][c]` and `dp[r][c-1]`, or `1 + min(top, left, top-left)` for Maximal Square).
- **Examples:** Unique Paths, Minimum Path Sum, Pascal's Triangle II (119), Maximal Square.

### 7. Interval DP
- **When:** Merging adjacent elements, bursting/removing elements in a range, or matching ends of a substring (`N <= 500`).
- **State:** `dp[l][r]` = best answer for subarray/substring `[l..r]`.
- **Approach:** Loop by **interval length** `len = 1..n` (so smaller intervals are ready first), and try every split/last-action point `k` inside `[l..r]`:
  $$dp[l][r] = \min/\max_{l \le k \le r} \big(dp[l][k] + dp[k+1][r] + \text{mergeCost}(l, k, r)\big)$$
- **Examples:** Burst Balloons, Longest Palindromic Subsequence, Minimum Cost to Merge Stones.

### 8. State-Machine DP
- **When:** At each step `i`, you are in one of a small fixed set of modes (e.g., `holding_stock`, `not_holding`, `cooldown`).
- **State:** `dp[i][state]` (usually compresses to just `O(1)` variables).
- **Approach:** Draw the state transition diagram (arrows between modes) and update each mode from valid previous modes.
- **Examples:** Best Time to Buy & Sell Stock with Cooldown / Fee / K Transactions.

### 9. Tree / DAG DP
- **When:** Optimizing over a tree (parent-child constraints) or a DAG (longest path).
- **State:** `dp[u]` (or `dp[u][0/1]` for take/skip `u`) computed in **postorder** (bottom-up from leaves).
- **Approach:** Solve all children `v` first, then combine `dp[v]` into `dp[u]`.
- **Examples:** House Robber III, Binary Tree Cameras, Longest Increasing Path in a Matrix.

### 10. Bitmask DP
- **When:** Constraints are tiny ($N \le 20$) and you need to track **which subset** of elements has been visited/used.
- **State:** `dp[mask]` (or `dp[mask][last]`) where bit `i` of `mask` is `1` if element `i` is used.
- **Approach:** Transition from `mask` to `mask | (1 << next)` for each unused bit `next`.
- **Examples:** Traveling Salesman, Partition to K Equal Sum Subsets.

## Code Skeleton
```cpp
// Partition DP Skeleton: min cost to split 0..n-1 into contiguous subarrays
long long partitionDP(int n) {
    const long long INF = 4e18;
    vector<long long> dp(n + 1, INF);
    dp[0] = 0; // Empty prefix costs 0

    for (int i = 1; i <= n; i++) {
        for (int j = 0; j < i; j++) {
            // Last subarray is [j .. i-1]
            long long subCost = /* O(1) cost of [j .. i-1] using prefix sums */;
            dp[i] = min(dp[i], dp[j] + subCost);
        }
    }
    return dp[n];
}
```

## Traps
- **Overwriting Needed Previous-Row Values**: Iterating left-to-right in a compressed 1D 0/1 Knapsack corrupts `dp[w - x]` (uses the same item multiple times).
- **Off-by-One Base Cases**: Using size `n + 1` (where `dp[0]` is the empty prefix) eliminates most boundary `if` checks in Partition and String DP.
- **Integer Overflow in Counting/Min-Cost**: Use `long long` for large sums/costs and a safe sentinel (`1e9` for `int`, `4e18` for `long long`, never `INT_MAX` / `LLONG_MAX`) so adding `+ cost` doesn't overflow.
