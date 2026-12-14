class Solution {
public:
    int count = 0;

    void solve(int row, int n, vector<string>& board) {
        if (row == n) {
            count++;
            return;
        }

        for (int col = 0; col < n; col++) {

            bool safe = true;

            // Check upper rows
            for (int i = 0; i < row; i++) {

                // Same column
                if (board[i][col] == 'Q') {
                    safe = false;
                    break;
                }

                // Left diagonal
                if (col - (row - i) >= 0 &&
                    board[i][col - (row - i)] == 'Q') {
                    safe = false;
                    break;
                }

                // Right diagonal
                if (col + (row - i) < n &&
                    board[i][col + (row - i)] == 'Q') {
                    safe = false;
                    break;
                }
            }

            if (safe) {
                board[row][col] = 'Q';

                solve(row + 1, n, board);

                // Backtracking
                board[row][col] = '.';
            }
        }
    }

    int totalNQueens(int n) {
        vector<string> board(n, string(n, '.'));

        solve(0, n, board);

        return count;
    }
};
