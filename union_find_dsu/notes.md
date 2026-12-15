# Union-Find (Disjoint Set Union / DSU)

## Signals
- Dynamic connectivity: edges are added one by one and you need to query whether two nodes belong to the same component.
- Undirected graph asking to **count connected components**, **detect a cycle / redundant edge**, or find the **minimum operations to connect** all components.
- Problems with multiple edge types or Kruskal-style greedy merging (process higher-priority edges first).

## Useful Observations
- **Path Compression + Union by Rank/Size**: Combining `find(x)` path compression with union by rank (or size) gives nearly $O(1)$ amortized time per operation—$O(\alpha(n))$.
- **Cycle Detection in Undirected Graphs**: When processing edge `(u, v)`, if `find(u) == find(v)` before uniting, `u` and `v` are already connected, so `(u, v)` forms a cycle (redundant edge).
- **Counting Components**: Start with `components = n` and decrement `components--` every time `unite(u, v)` successfully merges two distinct sets (`pu != pv`).
- **Spanning Tree Edge Budget**: Connecting `n` nodes requires at least `n - 1` edges; if `edges.size() < n - 1`, full connectivity is impossible. Extra edges (`edges` that fail `unite`) can be rewired to bridge remaining components.
- **Dual DSU for Shared vs. Exclusive Edges**: When two agents (e.g., Alice and Bob) share some edges and have exclusive edges, process shared edges **first** into both DSUs greedily, then process each agent's exclusive edges.

## Key Variations
- **Connected Components**: Unite adjacent/connected pairs and return remaining `components` (Number of Provinces, 547).
- **Redundant Connection**: Iterate edges in order and return the first edge where `find(u) == find(v)` (Redundant Connection, 684).
- **Connect Network**: If `edges.size() < n - 1` return `-1`; otherwise return `components - 1` (Number of Operations to Make Network Connected, 1319).
- **Max Edges to Remove (Dual DSU)**: Sort/process type-3 (shared) edges first, then type-1 and type-2; count kept edges and return `totalEdges - kept` if both DSUs have `components == 1` (1579).

## Code Skeleton
```cpp
class DSU {
public:
    vector<int> parent, rank_;
    int components;

    DSU(int n) : parent(n), rank_(n, 0), components(n) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]); // Path compression
        return parent[x];
    }

    bool unite(int a, int b) {
        int pa = find(a), pb = find(b);
        if (pa == pb) return false; // Already connected (cycle)

        if (rank_[pa] < rank_[pb]) swap(pa, pb);
        parent[pb] = pa;
        if (rank_[pa] == rank_[pb]) rank_[pa]++;
        components--;
        return true;
    }
};
```

## Traps
- **0-Indexed vs. 1-Indexed Nodes**: Problems like 684 and 1579 use 1-indexed vertices (`1..n`); allocate `DSU(n + 1)` (or subtract `1` from each node) to avoid out-of-bounds access.
- **Missing Path Compression or Rank**: Without path compression/rank, `find` degrades to $O(n)$ on skewed trees and can TLE.
- **Wrong Edge Order in Dual DSU (1579)**: Processing type-1 or type-2 edges before type-3 wastes edges because a type-3 edge serves both Alice and Bob at once.
- **Forgetting the `edges < n - 1` Check (1319)**: You need at least `n - 1` total edges to connect `n` nodes; without enough cables, even knowing `components - 1` isn't enough.
