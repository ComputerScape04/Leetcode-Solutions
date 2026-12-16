class Solution {
public:
    int swimInWater(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<tuple<int, int, int>>> minHeap;

        int time = 0;
        int dirs[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

        minHeap.push({grid[0][0], 0, 0});

        while(!minHeap.empty()) {
            auto [e, r, c] = minHeap.top();
            minHeap.pop();

            time = max(time, e);
            if (r == m-1 && c == n-1)
                return time;

            for (auto& d : dirs) {
                int nr = d[0] + r;
                int nc = d[1] + c;
                if (nr >= 0 && nr < m && nc >= 0 && nc < n && grid[nr][nc] != -1) {
                    minHeap.push({grid[nr][nc], nr, nc});
                    grid[nr][nc] = -1;
                }
            }
        }

        return time;
    }
};
