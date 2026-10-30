class Solution {
public:
    int cherryPickup(vector<vector<int>>& grid) {
        int rows = grid.size();
        int cols = grid[0].size();

        vector<vector<vector<int>>> dp(
            rows,
            vector<vector<int>>(
                cols, vector<int>(cols, 0)
            )
        );

        // Base case: Last row
        for (int j1 = 0; j1 < cols; j1++) {
            for (int j2 = 0; j2 < cols; j2++) {

                if (j1 == j2) {
                    dp[rows - 1][j1][j2] =
                        grid[rows - 1][j1];
                } else {
                    dp[rows - 1][j1][j2] =
                        grid[rows - 1][j1] +
                        grid[rows - 1][j2];
                }
            }
        }

        // Fill DP from bottom to top
        for (int i = rows - 2; i >= 0; i--) {

            for (int j1 = 0; j1 < cols; j1++) {
                for (int j2 = 0; j2 < cols; j2++) {

                    int cherries;

                    if (j1 == j2) {
                        cherries = grid[i][j1];
                    } else {
                        cherries = grid[i][j1] +
                                   grid[i][j2];
                    }

                    int maxi = INT_MIN;

                    // Try all 9 moves
                    for (int d1 = -1; d1 <= 1; d1++) {
                        for (int d2 = -1; d2 <= 1; d2++) {

                            int nj1 = j1 + d1;
                            int nj2 = j2 + d2;

                            if (nj1 >= 0 && nj1 < cols &&
                                nj2 >= 0 && nj2 < cols) {

                                maxi = max(
                                    maxi,
                                    dp[i + 1][nj1][nj2]
                                );
                            }
                        }
                    }

                    dp[i][j1][j2] = cherries + maxi;
                }
            }
        }

        // Robots start at (0,0) and (0,cols-1)
        return dp[0][0][cols - 1];
    }
};