class Solution {
public:                            
    vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
        int n = graph.size();
        
        vector<int> result;
        vector<int> outdegree(n);
        vector<vector<int>> revAdj(n);
        queue<int> q;

        for (int i = 0; i < n; i++) {
            // construct a reverse adjacency list
            for (int j = 0; j < graph[i].size(); j++)
                revAdj[graph[i][j]].push_back(i);
            
            // store outdegree of each node
            outdegree[i] = graph[i].size();
            if (!outdegree[i])
                q.push(i);
        }

        while(!q.empty()) {
            int terminalNode = q.front();
            q.pop();
            result.push_back(terminalNode);

            // subtract out degree of terminalNode's predecessors
            for (int pred : revAdj[terminalNode]) {
                if (--outdegree[pred] == 0)
                    q.push(pred);
            }
        }

        sort(result.begin(), result.end());
        return result;
    }
};
