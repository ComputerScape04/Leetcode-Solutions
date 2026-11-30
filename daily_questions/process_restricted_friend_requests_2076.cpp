/* TLE Solution - Ultra Brute Force */
class Solution {
public:
    bool doesPathExist(vector<vector<int>>& adj, vector<bool>& visited, int s, int d) {
        queue<int> q;
        q.push(s);
        visited[s] = true;

        while(!q.empty()) {
            int currNode = q.front();
            q.pop();

            for (int i = 0; i < adj[currNode].size(); i++) {
                if (!visited[adj[currNode][i]]) {
                    if (d == adj[currNode][i]) {
                        return true;
                    }

                    visited[adj[currNode][i]] = true;
                    q.push(adj[currNode][i]);
                }
            }
        }

        return false;
    }

    void addEdge(vector<vector<int>>& adjList, int n1, int n2) {
        adjList[n1].push_back(n2);
        adjList[n2].push_back(n1);
    }

    void removeEdge(vector<vector<int>>& adjList, int n1, int n2) {
        adjList[n1].pop_back();
        adjList[n2].pop_back();
    }

    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        vector<vector<int>> adjList(n);
        vector<bool> result;

        for (vector<int> e : requests) {
            addEdge(adjList, e[0], e[1]);
            bool pathExists = false;

            for (const vector<int> &r : restrictions) {
                vector<bool> visited(n);
                if (pathExists = doesPathExist(adjList, visited, r[0], r[1])) {
                    removeEdge(adjList, e[0], e[1]);
                    result.push_back(false);
                    break;
                }
            }

            if (!pathExists)
                result.push_back(true);
        }

        return result;
    }
};

/* Optimized - Disjoint Set Union (Union-find) */
class Solution {
public:
    void merge(vector<int>& parent, int u, int v) {
        parent[u] = v;
    }

    int find(vector<int>& parent, int u) {
        if (parent[u] != u)
            parent[u] = find(parent, parent[u]); // path compression
        return parent[u];
    }

    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        vector<int> parent(n);
        vector<bool> result;

        for (int i = 0; i < n; i++)
            parent[i] = i;

        for (const vector<int> &e : requests) {
            int ru = find(parent, e[0]);
            int rv = find(parent, e[1]);
            bool pathExists = false;

            for (const vector<int> &r : restrictions) {
                int rx = find(parent, r[0]);
                int ry = find(parent, r[1]);

                if ((rx == ru && ry == rv) || (rx == rv && ry == ru)) {
                    pathExists = true;
                    result.push_back(false);
                    break;
                }
            }

            if (!pathExists) {
                merge(parent, ru, rv);
                result.push_back(true);
            }
        }

        return result;
    }
};
