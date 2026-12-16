class Solution {
public:
    void merge(vector<int>& parent, int i, int j) {
        parent[find(parent, j)] = find(parent, i);
    }

    int find(vector<int>& parent, int i) {
        if (parent[i] != i) {
            parent[i] = find(parent, parent[i]);
        }
        return parent[i];
    }

    int manhattanDistance(int xi, int xj, int yi, int yj) {
        return abs(xi - xj) + abs(yi - yj);
    }

    int minCostConnectPoints(vector<vector<int>>& points) {
        // {distance, {edge}} --> where edge = {i, j}
        priority_queue<pair<int, pair<int, int>>, 
            vector<pair<int, pair<int, int>>>, greater<pair<int, pair<int, int>>>> weightedEdgeQueue;
        int n = points.size();

        for (int i = 0; i < n-1; i++) {
            for (int j = i+1; j < n; j++) {
                int distance = manhattanDistance(points[i][0], points[j][0], points[i][1], points[j][1]);
                weightedEdgeQueue.push({distance, {i, j}});
            }
        }

        vector<int> parent(n);
        iota(parent.begin(), parent.end(), 0);

        // construct the min cost spanning tree
        int cost = 0;
        int edgeCount = 0;
        while(edgeCount != n-1) {
            auto [d, edge] = weightedEdgeQueue.top();
            weightedEdgeQueue.pop();

            // check if edge inclusion forms a cycle
            if (find(parent, edge.first) == find(parent, edge.second))
                continue;
            
            // if not, merge them
            merge(parent, edge.first, edge.second);

            cost += d;
            edgeCount += 1;
        }

        return cost;
    }
};
