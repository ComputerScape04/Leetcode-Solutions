class Solution {
public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> adjList(numCourses);
        vector<int> indegree(numCourses);
        vector<int> result;

        for (const vector<int>& edge : prerequisites) {
            adjList[edge[1]].push_back(edge[0]);
            indegree[edge[0]]++;
        }
        
        queue<int> startingPoint;
        for (int i = 0; i < numCourses; i++)
            if (indegree[i] == 0)
                startingPoint.push(i);

        vector<int> visited(numCourses);
        while(!startingPoint.empty()) {
            int currNode = startingPoint.front();
            visited[currNode] = 1; // visiting
            startingPoint.pop();

            for (int i = 0; i < adjList[currNode].size(); i++) {
                // back edge -- therefore there is a cycle
                if (visited[adjList[currNode][i]] == 1)
                    return {};
                // unvisited
                if (visited[adjList[currNode][i]] == 0) {
                    if(--indegree[adjList[currNode][i]] == 0) {
                        startingPoint.push(adjList[currNode][i]);
                    }
                }
            }

            visited[currNode] = 2; // visited
            result.push_back(currNode);
        }

        for (int i : indegree)
            if (i != 0)
                return {};

        return result;
    }
};
