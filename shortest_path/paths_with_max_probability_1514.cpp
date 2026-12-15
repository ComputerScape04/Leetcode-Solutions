class Solution {
public:
    double maxProbability(int n, vector<vector<int>>& edges, vector<double>& succProb, int start_node, int end_node) {
        vector<vector<pair<int, double>>> adjList(n); // node, probability
        vector<double> prob(n, INT_MIN);
        vector<int> visited(n);
        priority_queue<pair<double, int>> maxHeap; // {probability, node}

        prob[start_node] = 1.0;

        for (int i = 0; i < edges.size(); i++) {
            adjList[edges[i][0]].push_back({edges[i][1], succProb[i]});
            adjList[edges[i][1]].push_back({edges[i][0], succProb[i]});
        }

        maxHeap.push({prob[start_node], start_node});
        while(!maxHeap.empty()) {
            auto [probability, currNode] = maxHeap.top();
            visited[currNode] = 1;
            maxHeap.pop();

            // skip if probability of current node is already greater than the one stored in heap
            if (prob[currNode] > probability)
                continue;

            for (const pair<int, double>& neighbor : adjList[currNode]) {
                int node = neighbor.first;
                double edgeProb = neighbor.second;

                if (!visited[node] && prob[node] < prob[currNode] * edgeProb) {
                    prob[node] = prob[currNode] * edgeProb;
                    maxHeap.push({prob[node], node});
                }
            }
        }

        return prob[end_node] == INT_MIN ? 0 : prob[end_node];
    }
};
