/* BFS Solution */
class Solution {
public:
    void bfs(vector<vector<int>>& isConnected, vector<bool>& visited, int i) {
        queue<int> q;
        q.push(i);
        visited[i] = true;

        while(!q.empty()) {
            int currCity = q.front();
            q.pop();

            for (int j = 0; j < isConnected[currCity].size(); j++) {
                if (!visited[j] && isConnected[currCity][j] == 1) {
                    visited[j] = 1;
                    q.push(j);
                }
            }
        }
    }

    int findCircleNum(vector<vector<int>>& isConnected) {
        int n = isConnected.size();
        vector<bool> visited(n, false);
        int provinceCount = 0;

        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                bfs(isConnected, visited, i);
                provinceCount++;
            }
        }

        return provinceCount;
    }
};

/* Union-find solution */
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

    int findCircleNum(vector<vector<int>>& isConnected) {
        int n = isConnected.size();
        vector<int> uf(n);
        unordered_set<int> provinces;

        // for (int i = 0; i < n; i++)
        //     uf[i] = i;

        iota(uf.begin(), uf.end(), 0);

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (i != j && isConnected[i][j] == 1 && find(uf, i) != find(uf, j)) {
                    unify(uf, i, j);
                }
            }
        }

        for (int i = 0; i < n; i++)
            provinces.insert(find(uf, uf[i]));

        return provinces.size();
    }
};
