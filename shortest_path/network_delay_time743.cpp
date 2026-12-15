class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector<vector<pair<int, int>>> adjList(n+1);

        for (const vector<int>& edge : times) {
            adjList[edge[0]].push_back({edge[1], edge[2]});
        }

        vector<int> distance(n+1, INT_MAX);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> minHeap;

        distance[k] = 0;
        minHeap.push({distance[k], k});

        while(!minHeap.empty()) {
            auto [d, node] = minHeap.top();
            minHeap.pop();
            
            // if distance to node is already smaller than 
            if (distance[node] < d)
                continue;

            for (const pair<int, int>& neighbor : adjList[node]) {
                if (distance[node] + neighbor.second < distance[neighbor.first]) {
                    distance[neighbor.first] = distance[node] + neighbor.second;
                    minHeap.push({distance[neighbor.first], neighbor.first});
                }
            }
        }

        int res = *max_element(distance.begin()+1, distance.end());
        return (res == INT_MAX) ? -1 : res;
    }
};
