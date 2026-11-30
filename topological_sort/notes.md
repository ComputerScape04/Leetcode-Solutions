# Topological Sort

## Signals
- Directed graph with prerequisite or dependency ordering (`a` must come before `b`).
- Problem asks whether all tasks/courses can be completed (directed cycle detection).
- Problem asks for a valid linear ordering of nodes, or nodes that cannot reach any cycle (safe states).

## Useful Observations
- **Kahn's Algorithm (BFS + In-Degree)**: Repeatedly peel nodes with `indegree == 0` and decrement neighbors' in-degrees. If `processed < n`, a directed cycle exists.
- **Simulate Node Removal**: You don't delete nodes from `adj`; popping `u` and doing `--indegree[v]` simulates removing `u` and its outgoing edges in $O(\text{out-degree}(u))$.
- **3-State DFS for Directed Cycles**: Use `0` (unvisited), `1` (visiting / on current recursion path), and `2` (visited / safe). Seeing a neighbor with state `1` means a back-edge (cycle).
- **Reverse Graph for Terminal / Safe Nodes**: To find nodes where *every* path ends at a terminal node (`outdegree == 0`), reverse the edges and run Kahn's algorithm starting from `outdegree == 0`.
- **Lexicographically Smallest Order**: Replace `queue<int>` with a min-heap (`priority_queue<int, vector<int>, greater<int>>`) in Kahn's algorithm.

## Key Variations
- **Feasibility / Cycle Detection**: Return `true` iff `order.size() == n` (Course Schedule).
- **Construct Valid Order**: Return `order` if `order.size() == n`, else `{}` (Course Schedule II).
- **Eventual Safe States**: Run Kahn's on the reversed graph using `outdegree`, or run 3-state DFS where nodes finishing with state `2` are safe.

## Code Skeleton
```cpp
// Kahn's Algorithm (BFS Topological Sort + Cycle Detection)
vector<int> topoSort(int n, const vector<vector<int>>& adj) {
    vector<int> indegree(n, 0);
    for (int u = 0; u < n; u++) {
        for (int v : adj[u]) indegree[v]++;
    }

    queue<int> q;
    for (int i = 0; i < n; i++) {
        if (indegree[i] == 0) q.push(i);
    }

    vector<int> order;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);
        for (int v : adj[u]) {
            if (--indegree[v] == 0) q.push(v);
        }
    }

    return (int)order.size() == n ? order : vector<int>{};
}
```

## Traps
- **Reversed Edge Direction**: Double-check whether `[a, b]` means `a -> b` or `b -> a` (e.g., in Course Schedule, `[a, b]` means `b` is a prerequisite for `a`, so the edge is `b -> a`).
- **2-State `visited` in Directed DFS**: A single `bool visited` fails on DAG cross-edges (`0 -> 1 -> 2` and `0 -> 2`); you must distinguish *on current path* (`1`) from *fully explored* (`2`).
- **Self-Loops**: A node with `u -> u` has `indegree >= 1` (and `outdegree >= 1`), so it is part of a cycle and can never be topological-sorted or safe.
