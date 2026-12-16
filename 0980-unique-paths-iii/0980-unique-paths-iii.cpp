class Solution {
public:

    int dfs(vector<vector<int>>& grid, int x, int y, int count) {

        int m = grid.size();
        int n = grid[0].size();

        // Destination reached
        if (grid[x][y] == 2) {
            return (count == 0) ? 1 : 0;
        }

        // Mark current cell visited
        int temp = grid[x][y];
        grid[x][y] = -1;

        int paths = 0;

        int dx[4] = {0, 0, 1, -1};
        int dy[4] = {1, -1, 0, 0};

        for (int i = 0; i < 4; i++) {

            int nx = x + dx[i];
            int ny = y + dy[i];

            if (nx >= 0 && nx < m && ny >= 0 && ny < n &&
                grid[nx][ny] != -1) {

                paths += dfs(grid, nx, ny, count - 1);
            }
        }

        // Backtrack
        grid[x][y] = temp;

        return paths;
    }

    int uniquePathsIII(vector<vector<int>>& grid) {

        int m = grid.size();
        int n = grid[0].size();

        int sx = 0, sy = 0;
        int count = 0;

        // Count all empty cells and find starting point
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {

                if (grid[i][j] == 1) {
                    sx = i;
                    sy = j;
                }

                if (grid[i][j] == 0) {
                    count++;
                }
            }
        }

        // Count represents empty cells still to visit
        return dfs(grid, sx, sy, count + 1);
    }
};
