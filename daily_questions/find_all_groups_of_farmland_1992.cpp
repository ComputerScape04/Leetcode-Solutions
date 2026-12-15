class Solution {
public:
    void dfs(vector<vector<int>>& land, int m, int n, vector<int>& sameRow, vector<int>& sameCol, int r, int c, int i, int j) {
        land[i][j] = 2; // marking land as 2 means it has been visited

        // if same row
        if (i == r) {
            sameRow[0] = i;
            sameRow[1] = j;
        }
        else if (j == c) {
            sameCol[0] = i;
            sameCol[1] = j;
        }

        // traverse neighboring nodes
        if (i+1 < m && land[i+1][j] == 1) // go down
            dfs(land, m, n, sameRow, sameCol, r, c, i+1, j);
        if (j+1 < n && land[i][j+1] == 1) // go right
            dfs(land, m, n, sameRow, sameCol, r, c, i, j+1);
    }

    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        vector<vector<int>> res;

        int m = land.size();
        int n = land[0].size();

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (land[i][j] == 1) {
                    vector<int> coordinates;
                    vector<int> sameRow = {i, j};
                    vector<int> sameCol = {i ,j};
                    coordinates.push_back(i);
                    coordinates.push_back(j);

                    dfs(land, m, n, sameRow, sameCol, i, j, i, j);
                    // width 1 vertical rectangle
                    if (!sameRow.size()) {
                        coordinates.push_back(sameCol[0]);
                        coordinates.push_back(sameCol[1]);
                    }
                    else if (!sameCol.size()) {
                        coordinates.push_back(sameRow[0]);
                        coordinates.push_back(sameRow[1]);
                    }
                    else {
                        coordinates.push_back(sameCol[0]);
                        coordinates.push_back(sameRow[1]);
                    }

                    res.push_back(coordinates);
                }
            }
        }

        return res;
    }
};
