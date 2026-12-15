class Solution {
public:
    int minimumEffortPath(vector<vector<int>>& heights) {
        priority_queue<pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>, greater<pair<int, pair<int, int>>>> maxHeap; // {MAD, {i, j}} -- max heap

        int m = heights.size();
        int n = heights[0].size();

        vector<vector<int>> visited(m, vector<int>(n));

        maxHeap.push({0, {0, 0}});

        while(!maxHeap.empty()) {
            auto [diff, coords] = maxHeap.top();
            int i = coords.first;
            int j = coords.second;
            maxHeap.pop();

            if (visited[i][j]) continue;
            if (i == m-1 && j == n-1)
                return diff;

            visited[i][j] = 1;

            if (i-1 >= 0 && !visited[i-1][j]) {
                int absDiff = abs(heights[i-1][j] - heights[i][j]);
                maxHeap.push({max(diff, absDiff), {i-1, j}});
            }
            if (i+1 < m && !visited[i+1][j]) {
                int absDiff = abs(heights[i+1][j] - heights[i][j]);
                maxHeap.push({max(diff, absDiff), {i+1, j}});
            }
            if (j-1 >= 0 && !visited[i][j-1]) {
                int absDiff = abs(heights[i][j-1] - heights[i][j]);
                maxHeap.push({max(diff, absDiff), {i, j-1}});
            }
            if (j+1 < n && !visited[i][j+1]) {
                int absDiff = abs(heights[i][j+1] - heights[i][j]);
                maxHeap.push({max(diff, absDiff), {i, j+1}});
            }
        }

        return 0;
    }
};
