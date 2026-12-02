class Solution {
public:
    vector<bool> checkIfPrerequisite(int numCourses, vector<vector<int>>& prerequisites, vector<vector<int>>& queries) {
        
        vector<vector<int>> adjList(numCourses);
        vector<unordered_set<int>> prereq(numCourses); // storing course order
        vector<int> indegree(numCourses);
        queue<int> q;
        vector<bool> result;

        // construct directed adjacency list
        for (vector<int> &edge : prerequisites) {
            adjList[edge[0]].push_back(edge[1]);
            indegree[edge[1]]++; // compute indegree of node simultaneously
        }

        // put indegree 0 nodes in a queue
        for (int i = 0; i < numCourses; i++)
            if (!indegree[i])
                q.push(i);

        // kahn's algorithm
        int i = 0;
        while(!q.empty()) {
            int currNode = q.front();
            q.pop();
            
            // decrement indegree of nodes connected currNode
            for (int i = 0; i < adjList[currNode].size(); i++) {
                prereq[adjList[currNode][i]].insert(currNode); // currNode is a prereq of next node
                // all ancestor nodes of currNode are also prerequistes of next node
                for (int p : prereq[currNode])
                    prereq[adjList[currNode][i]].insert(p);

                if (--indegree[adjList[currNode][i]] == 0)
                    q.push(adjList[currNode][i]);
            }
        }

        // process queries
        for (vector<int>& q : queries) {
            result.push_back(prereq[q[1]].count(q[0]) > 0);
        }

        return result;
    }
};
