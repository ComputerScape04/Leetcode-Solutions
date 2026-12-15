class Solution {
public:
    void merge(vector<int>& parent, int i, int j) {
        parent[find(parent, j)] = parent[find(parent, i)];
    }

    int find(vector<int>& parent, int i) {
        if (parent[i] != i) {
            parent[i] = find(parent, parent[i]);
        }
        return parent[i];
    }

    int maxNumEdgesToRemove(int n, vector<vector<int>>& edges) {
        vector<int> commonParent(n+1);

        for (int i = 1; i <= n; i++) {
            commonParent[i] = i;
        }

        int discardedEdges = 0;
        int aliceComponents = n;
        int bobComponents = n;

        // construct common graph for both Alice and Bob
        for (vector<int>& edge : edges) {
            if (edge[0] == 3) {
                // merge the disjoint sets
                if (find(commonParent, edge[1]) != find(commonParent, edge[2])) {
                    merge(commonParent, edge[1], edge[2]);
                    aliceComponents -= 1;
                    bobComponents -= 1;
                }
                else {
                    discardedEdges += 1;
                }
            }
        }

        vector<int> aliceParent(commonParent);
        vector<int> bobParent(commonParent);

        for (vector<int>& edge : edges) {
            // Alice edge
            if (edge[0] == 1) {
                // if not disjoint, discard edge
                if (find(aliceParent, edge[1]) == find(aliceParent, edge[2])) {
                    discardedEdges += 1;
                }
                else {
                    // otherwise merge the disjoint sets
                    merge(aliceParent, edge[1], edge[2]);
                    aliceComponents -= 1;
                }
            }
            else if (edge[0] == 2) {
                // if not disjoint, discard edge
                if (find(bobParent, edge[1]) == find(bobParent, edge[2])) {
                    discardedEdges += 1;
                }
                else {
                    // otherwise merge the disjoint sets
                    merge(bobParent, edge[1], edge[2]);
                    bobComponents -= 1;
                }
            }
        }

        if (aliceComponents != 1 || bobComponents != 1)
            return -1;

        return discardedEdges;
    }
};
