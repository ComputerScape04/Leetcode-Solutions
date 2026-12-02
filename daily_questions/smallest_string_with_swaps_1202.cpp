/* BFS + Sorting */
class Solution {
public:
    void bfs(vector<vector<int>>& adjList, vector<bool> &visited, vector<int>& indices, int startNode, string& component, string& s) {
        queue<int> q;
        q.push(startNode);
        visited[startNode] = true;
        component += s[startNode];
        indices.push_back(startNode);

        while(!q.empty()) {
            int currNode = q.front();
            q.pop();

            for (int i = 0; i < adjList[currNode].size(); i++) {
                if (!visited[adjList[currNode][i]]) {
                    q.push(adjList[currNode][i]);
                    visited[adjList[currNode][i]] = true;
                    component += s[adjList[currNode][i]];
                    indices.push_back(adjList[currNode][i]);
                }
            }
        }

        sort(indices.begin(), indices.end());
        sort(component.begin(), component.end());
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        string result(s.size(), ' ');

        vector<vector<int>> adjList(s.size());
        for (vector<int>& edge : pairs) {
            adjList[edge[0]].push_back(edge[1]);
            adjList[edge[1]].push_back(edge[0]);
        }

        vector<bool> visited(s.size());
        for (int i = 0; i < s.size(); i++) {
            string component;
            vector<int> indices;
            if (!visited[i]) {
                bfs(adjList, visited, indices, i, component, s);
                for (int i = 0; i < indices.size(); i++) {
                    result[indices[i]] = component[i];
                }
            }
        }

        return result;
    }
};

/* Union-find + Sorting */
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

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        string result(s.size(), ' ');

        int n = s.size();
        vector<int> uf(n);
        vector<vector<int>> groups(n);

        for (int i = 0; i < n; i++)
            uf[i] = i;

        // create disjoint set union
        for (vector<int>& p : pairs)
            unify(uf, p[0], p[1]);

        // group characters of s by their root in the disjoint set
        for (int i = 0; i < n; i++) {
            int root = find(uf, i);
            groups[root].push_back(s[i]);
        }

        // sort each group by descending order
        for (vector<int>& g : groups)
            sort(g.rbegin(), g.rend());

        for (int i = 0; i < n; i++) {
            int root = find(uf, i);
            result[i] = groups[root].back();
            groups[root].pop_back();
        }

        return result;
    }
};
