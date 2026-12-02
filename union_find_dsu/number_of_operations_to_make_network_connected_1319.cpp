class Solution {
public:
    int find(vector<int>& parent, int i) {
        if (parent[i] != i)
            parent[i] = find(parent, parent[i]);
        return parent[i];
    }

    void unify(vector<int>& parent, int i, int j) {
        parent[find(parent, j)] = find(parent, i);
    }

    int makeConnected(int n, vector<vector<int>>& connections) {
        if (connections.size() < n-1)
            return -1;

        vector<int> uf(n);
        iota(uf.begin(), uf.end(), 0);
        int extras = 0, components = n;

        for (const vector<int>& e : connections) {
            if (find(uf, e[0]) != find(uf, e[1])) {
                unify(uf, e[0], e[1]);
                components--;
            }
            else {
                extras++;
            }
        }

        return (extras >= components - 1) ? components - 1 : -1;
    }
};
