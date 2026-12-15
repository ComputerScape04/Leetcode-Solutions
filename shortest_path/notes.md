# Shortest Path

## Signals
- Weighted graph (or 2D grid with transition costs) asking for minimum cost, time, effort, or maximum probability from a source to a target (or all nodes).
- Constraints mention **non-negative weights** (Dijkstra), **at most `k` stops** (Bellman-Ford / level-order BFS), or **minimax path** (`max` edge along a path minimized).
- Unweighted graph asking for shortest path -> plain BFS suffices; weighted -> Dijkstra / Bellman-Ford.

## Useful Observations
- **Dijkstra (Non-Negative Weights)**: Use a min-heap (`priority_queue<..., greater<...>>`) storing `{distSoFar, node}` to always expand the globally smallest frontier first in $O((V + E) \log V)$.
- **Stale Entry Check on Pop**: A node may be pushed multiple times with better distances; immediately skip stale pops with `if (d > dist[u]) continue;` (or `if (visited[u]) continue;`).
- **Path State Belongs in the Heap**: Never track path cost/effort in a shared variable outside the heap—multiple paths are interleaved, so each heap entry must carry its own `distSoFar` / `maxEffortSoFar`.
- **Bellman-Ford for Stop-Limited Paths**: When edges are limited to at most `k` stops, run `k + 1` iterations over all edges using a snapshot `nextDist = dist` each round so updates don't cascade within the same step.
- **Transforming Non-Sum Objectives**: Standard Dijkstra works whenever the path cost is monotonic:
  - **Minimax Effort**: `newEffort = max(effort, abs(h[nr][nc] - h[r][c]))` with a min-heap.
  - **Max Probability**: `newProb = prob * edgeProb` with a **max-heap** (since probabilities $\in [0, 1]$ only decrease or stay equal).

## Key Variations
- **Single-Source All-Destinations**: Standard Dijkstra, return `max(dist[1..n])` if all reachable else `-1` (Network Delay Time, 743).
- **At Most `k` Stops**: Bellman-Ford for `k + 1` rounds with `nextDist` copy, or BFS/Dijkstra tracking `(node, stops)` (Cheapest Flights Within K Stops, 787).
- **Max Probability Path**: Max-heap Dijkstra initializing `prob[start] = 1.0` and relaxing when `p * w > prob[v]` (Path with Maximum Probability, 1514).
- **Grid Minimax Path**: 2D Dijkstra storing `{effort, {r, c}}` and returning `effort` on the first pop of `(m - 1, n - 1)` (Path With Minimum Effort, 1631).

## Code Skeleton
```cpp
// Standard Dijkstra (Non-Negative Edge Weights)
vector<int> dijkstra(int n, int src, const vector<vector<pair<int, int>>>& adj) {
    vector<int> dist(n, INT_MAX);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (d > dist[u]) continue; // Skip stale entry

        for (auto& [v, w] : adj[u]) {
            if (d + w < dist[v]) {
                dist[v] = d + w;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}
```

## Traps
- **Forgetting `if (d > dist[u]) continue;`**: Re-expanding outdated heap entries causes TLE on dense graphs.
- **Using Plain Dijkstra with `k` Stops**: Standard `dist[u]` pruning can discard a slightly costlier path that uses fewer stops and is needed to stay within `k` stops.
- **In-Place Relaxation in Bellman-Ford**: Updating `dist[v]` directly instead of `nextDist[v]` lets a single iteration chain multiple edges, violating the `k`-stop limit.
- **Using Dijkstra with Negative Weights**: Fails because a later negative edge can make an already-settled node cheaper; use Bellman-Ford instead.
