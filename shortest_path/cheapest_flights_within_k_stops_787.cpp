class Solution {
public:
    void dfs(vector<vector<pair<int, int>>>& adjList, int currNode, int dest, int stop, int k, int currCost, int &minCost, vector<vector<int>>& best) {
        if (stop > k || currCost >= minCost || currCost >= best[currNode][stop])
            return;

        best[currNode][stop] = currCost;
        
        for (pair<int, int>& neighbor : adjList[currNode]) {
            if (neighbor.first == dest) {
                minCost = min(minCost, currCost + neighbor.second);
            } 
            else {
                dfs(adjList, neighbor.first, dest, stop + 1, k, currCost + neighbor.second, minCost, best);
            }
        }
    }

    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        vector<vector<pair<int, int>>> adjList(n);
        vector<vector<int>> best(n, vector<int>(k + 1, INT_MAX));

        for (vector<int>& edge : flights) {
            adjList[edge[0]].push_back({edge[1], edge[2]});
        }

        int minCost = INT_MAX;
        int currCost = 0;

        dfs(adjList, src, dst, 0, k, currCost, minCost, best);

        return minCost == INT_MAX ? -1 : minCost;
    }
};
