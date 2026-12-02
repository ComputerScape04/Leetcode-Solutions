class Solution {
public:
    void unify(vector<int>& parent, int i, int j) {
        parent[find(parent, j)] = find(parent, i);
    }

    int find(vector<int>& parent, int i) {
        if (parent[i] != i)
            parent[i] = find(parent, parent[i]);
        return parent[i];
    }

    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        int n = edges.size();
        vector<int> uf(n+1);
        // we will ignore 0
        iota(uf.begin(), uf.end(), 0);
        
        for (const vector<int>& e : edges) {
            // already connected
            if (find(uf, e[0]) == find(uf, e[1])) {
                return e;
            }
            unify(uf, e[0], e[1]);
        }

        return {};
    }
};
