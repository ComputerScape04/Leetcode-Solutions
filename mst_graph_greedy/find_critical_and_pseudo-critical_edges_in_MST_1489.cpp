class Solution {
public:
    bool merge(vector<int>& parent, int i, int j) {
        i = find(parent, i);
        j = find(parent, j);

        if (i == j) {
            return false;
        }

        parent[j] = i;
        return true;
    }

    int find(vector<int>& parent, int i) {
        if (parent[i] != i) {
            parent[i] = find(parent, parent[i]);
        }
        return parent[i];
    }

    vector<vector<int>> findCriticalAndPseudoCriticalEdges(int n, vector<vector<int>>& edges) {
        /* 
            1. get the minimum spanning tree weight
            2. check for each edge
                - if it is a critical edge
                - if it is a pseudocritical edge
        */

        int ne = edges.size();
        
        vector<int> parent(n);
        iota(parent.begin(), parent.end(), 0);
        
        // add original index to edge list before sorting
        for (int i = 0; i < ne; i++)
            edges[i].push_back(i);

        sort(edges.begin(), edges.end(), [](const vector<int> &a, const vector<int>& b) {
            return a[2] < b[2];
        });

        int mstWeight = 0;
        for (const vector<int>& e : edges) {
            if (merge(parent, e[0], e[1])) {
                mstWeight += e[2];
            }
        }

        vector<int> critical;
        vector<int> pseudo;

        for (const vector<int>& e : edges) { // u v w i
            // dont include edge in MST (check for critical)
            int weight = 0;
            iota(parent.begin(), parent.end(), 0);
            for (const vector<int>& edge : edges) {
                if (e[3] != edge[3] && merge(parent, edge[0], edge[1])) {
                    weight += edge[2];
                }
            }

            if (weight != mstWeight) {
                critical.push_back(e[3]);
                continue;
            }

            // include edge in MST (check for pseudocritical)
            weight = e[2];
            iota(parent.begin(), parent.end(), 0);
            merge(parent, e[0], e[1]);
            for (const vector<int>& edge : edges) {
                if (merge(parent, edge[0], edge[1])) {
                    weight += edge[2];
                }
            }

            if (weight == mstWeight) {
                pseudo.push_back(e[3]);
            }
        }

        return {critical, pseudo};
    }
};
