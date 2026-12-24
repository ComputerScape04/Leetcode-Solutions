# MST & Graph Greedy

## Signals
- Problem asks for the **minimum total cost/weight** to connect all nodes or points into a single component (Minimum Spanning Tree).
- Problem asks to classify edges as **critical** (must appear in every MST) or **pseudo-critical** (can appear in some MST).
- Problem asks for the **minimum bottleneck** (smallest maximum edge/cell weight) along a path between two nodes (minimax path / Kruskal + DSU / Prim's / Dijkstra).

## Useful Observations
- **Kruskal's Algorithm (Edge-Centric, $O(E \log E)$)**: Sort edges by weight ascending, then greedily add each edge if `find(u) != find(v)` using DSU until `edgesUsed == n - 1`. Best for sparse graphs or when edge indices/weights matter (e.g., critical edges).
- **Dense Prim's Without a Heap ($O(V^2)$ Time, $O(V)$ Space)**: On complete graphs (like all pairs of 2D points, $E = O(V^2)$), maintain `minDist[i]` and `inMST[i]` and scan linearly for the closest unvisited node. Avoids storing $O(V^2)$ edges and removes the $\log V$ factor.
- **Minimax / Bottleneck Equivalence**: In *Swim in Rising Water* or *Path With Minimum Effort*, minimizing `max(weight on path)` can be solved by Prim's/Dijkstra (updating `max(curr, edgeWeight)`), Binary Search + BFS, or Kruskal's (stop as soon as `find(start) == find(end)`).
- **Critical vs. Pseudo-Critical Edges**:
  - **Critical**: Removing edge `e` increases the MST weight (or disconnects the graph).
  - **Pseudo-Critical**: Not critical, but *forcing* edge `e` into the MST first still yields the exact same `baseMSTWeight`.
- **Early Exit**: An MST on $n$ nodes always has exactly $n - 1$ edges—stop Kruskal's as soon as `edgesUsed == n - 1` (and return `-1` / impossible if `edgesUsed < n - 1`).

## Key Variations
- **Standard / Complete-Graph MST**: Connect all points with Manhattan/Euclidean distance (Dense Prim's $O(V^2)$ or Kruskal's).
- **Critical & Pseudo-Critical Edges**: Run Kruskal's once for `baseWeight`, then re-run per edge skipping it (critical test) or forcing it first (pseudo-critical test).
- **Minimax Path / Rising Water**: Min-heap BFS/Dijkstra tracking `max(time, elev)` or Kruskal's sorting cells by elevation and unioning adjacent cells until `find(0) == find(n*n - 1)`.

## Code Skeleton
```cpp
// Dense Prim's Algorithm: O(V^2) time, O(V) space (ideal for complete graphs)
int primMST(int n, const vector<vector<int>>& points) {
    vector<int> minDist(n, INT_MAX);
    vector<bool> inMST(n, false);
    minDist[0] = 0;

    int totalCost = 0;
    for (int step = 0; step < n; step++) {
        int u = -1;
        for (int i = 0; i < n; i++) {
            if (!inMST[i] && (u == -1 || minDist[i] < minDist[u])) {
                u = i;
            }
        }

        if (minDist[u] == INT_MAX) return -1; // Disconnected graph
        inMST[u] = true;
        totalCost += minDist[u];

        for (int v = 0; v < n; v++) {
            if (!inMST[v]) {
                int w = abs(points[u][0] - points[v][0]) + abs(points[u][1] - points[v][1]);
                minDist[v] = min(minDist[v], w);
            }
        }
    }
    return totalCost;
}
```

## Traps
- **Reading `parent[i]` Directly Without `find(i)`**: In Kruskal's DSU, `parent[i]` is not guaranteed to be compressed to the root; track `components` on each merge instead of counting unique values in `parent`.
- **Sorting Edges Without Preserving Original Index**: For critical/pseudo-critical edge problems, attach the original index `{w, u, v, origIdx}` before sorting `edges`.
- **Using $O(E \log E)$ Kruskal's on Dense $N \le 1000$ Graphs**: Building and sorting $5 \times 10^5$ edges wastes $O(N^2)$ memory; prefer $O(N^2)$ Prim's with $O(N)$ space.
- **Unreachable / Disconnected Graph**: Always verify `edgesUsed == n - 1` (Kruskal's) or `minDist[u] != INT_MAX` (Prim's).
