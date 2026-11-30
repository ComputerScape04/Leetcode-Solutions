# Graph BFS & DFS

## Signals
- 2D grid or adjacency list representing connected regions, islands, or reachable states.
- Problem asks for number of connected components, area/size of a region, or flood fill.
- Problem asks for **shortest path** in an unweighted graph or **minimum time/steps** to spread across a grid (use BFS).

## Useful Observations
- **DFS for Components, BFS for Shortest Steps**: Use DFS (or BFS) to count islands/areas; always use **BFS** when minimum distance or simultaneous level-by-level spreading is required.
- **Multi-Source BFS**: Push *all* initial sources (e.g., all initially rotten oranges) into the queue at step `0` before starting the loop to simulate simultaneous spread in $O(R \cdot C)$.
- **Mark Visited on Push (BFS), Not on Pop**: Marking a cell/node visited when pushing it into the queue prevents the same node from being enqueued multiple times and avoids TLE/MLE.
- **In-Place Grid Marking**: Mutating `grid[r][c]` (e.g., `'1' -> '0'` or `1 -> 2`) avoids allocating a separate `visited` matrix when input mutation is allowed.
- **Direction Array Pattern**: Use `int dirs[4][2] = {{1,0}, {-1,0}, {0,1}, {0,-1}};` to keep 4-directional neighbor traversal clean and bug-free.

## Key Variations
- **Flood Fill / Connected Components**: Count islands, compute max area of an island, or recolor a connected region.
- **Multi-Source BFS**: Rotting oranges, walls and gates, 01-matrix (track queue `sz = q.size()` per level to count elapsed minutes/steps).
- **Undirected Graph Traversal**: Build `adj[u]` and maintain `vector<bool> visited(n, false)` to explore components or detect cycles (`v != parent`).

## Code Skeleton
```cpp
// Multi-Source BFS Level-by-Level on a 2D Grid
int bfsGrid(vector<vector<int>>& grid) {
    int rows = grid.size(), cols = grid[0].size();
    queue<pair<int, int>> q;
    // 1. Seed all initial sources into q

    int steps = 0;
    int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    while (!q.empty()) {
        int sz = q.size();
        bool progressed = false;
        while (sz--) {
            auto [r, c] = q.front();
            q.pop();
            for (auto& d : dirs) {
                int nr = r + d[0], nc = c + d[1];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && grid[nr][nc] == 1) {
                    grid[nr][nc] = 2; // Mark visited on push
                    q.push({nr, nc});
                    progressed = true;
                }
            }
        }
        if (progressed) steps++;
    }
    return steps;
}
```

## Traps
- **Marking Visited on Pop in BFS**: Causes exponential duplicate pushes in grids where multiple neighbors reach the same cell.
- **Off-by-One Level Counting**: Incrementing `steps` after the last level (when no new cells were pushed) overcounts by `1`; only increment if new nodes were enqueued or track `fresh` count.
- **No-Op Flood Fill Infinite Loop**: In flood fill, if `startColor == newColor`, return immediately—otherwise mutating and re-checking `grid[r][c] == startColor` loops forever.
