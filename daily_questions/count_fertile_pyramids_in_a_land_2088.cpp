/* Brute Force (TLEs) */
class Solution {
public:
    int getPyramidCount(const vector<vector<int>>& grid, int row, int i, int j) {
        if (row >= grid.size() || i < 0 || j >= grid[0].size())
            return 0;

        for (int c = i; c <= j; c++) {
            if (!grid[row][c])
                return 0;
        }

        return 1 + getPyramidCount(grid, row + 1, i-1, j+1);
    }

    int getInversePyramidCount(const vector<vector<int>>& grid, int row, int i, int j) {
        if (row < 0 || i < 0 || j >= grid[0].size())
            return 0;

        for (int c = i; c <= j; c++) {
            if (!grid[row][c])
                return 0;
        }

        return 1 + getInversePyramidCount(grid, row - 1, i-1, j+1);
    }

    int countPyramids(vector<vector<int>>& grid) {
        int pyramidCount = 0;

        int m = grid.size();
        int n = grid[0].size();
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j]) {
                    pyramidCount += getPyramidCount(grid, i+1, j-1, j+1);
                    pyramidCount += getInversePyramidCount(grid, i-1, j-1, j+1);
                }
            }
        }

        return pyramidCount;
    }
};

/* Optimized */
class Solution {
public:
    int getPyramidCount(const vector<vector<int>>& grid, int r, int c, vector<vector<int>>& memo) {
        if (r >= grid.size() || c < 0 || c >= grid[0].size() || grid[r][c] == 0)
            return 0;

        if (memo[r][c] != -1)
            return memo[r][c];

        int h = 1;
        if (r + 1 < grid.size() && c + 1 < grid[0].size() && c - 1 >= 0 && grid[r+1][c] == 1) {
            h = 1 + min(
                getPyramidCount(grid, r + 1, c - 1, memo),
                getPyramidCount(grid, r + 1, c + 1, memo)
            );
        }

        return memo[r][c] = h;
    }

    int getInversePyramidCount(const vector<vector<int>>& grid, int r, int c, vector<vector<int>>& memo) {
        if (r >= grid.size() || c < 0 || c >= grid[0].size() || grid[r][c] == 0)
            return 0;

        if (memo[r][c] != -1)
            return memo[r][c];

        int h = 1;
        if (r - 1 >= 0 && c + 1 < grid[0].size() && c - 1 >= 0 && grid[r-1][c] == 1) {
            h = 1 + min(
                getInversePyramidCount(grid, r - 1, c - 1, memo),
                getInversePyramidCount(grid, r - 1, c + 1, memo)
            );
        }

        return memo[r][c] = h;
    }

    int countPyramids(vector<vector<int>>& grid) {
        int pyramidCount = 0;

        int m = grid.size();
        int n = grid[0].size();

        vector<vector<int>> memo1(m, vector<int>(n, -1));
        vector<vector<int>> memo2(m, vector<int>(n, -1));

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j]) {
                    pyramidCount += max(0, getPyramidCount(grid, i, j, memo1)-1);
                    pyramidCount += max(0, getInversePyramidCount(grid, i, j, memo2)-1);
                }
            }
        }

        return pyramidCount;
    }
};
