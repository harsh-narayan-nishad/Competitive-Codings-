#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    vector<char> direction = {'D', 'L', 'R', 'U'};
    vector<int> deltaRow = {1, 0, 0, -1};
    vector<int> deltaCol = {0, -1, 1, 0};

    // Check whether the cell can be used in the current path.
    bool canMove(int row, int col, vector<vector<int>>& maze,
                 vector<vector<int>>& visited, int n) {
        return row >= 0 && row < n &&
               col >= 0 && col < n &&
               maze[row][col] == 1 &&
               visited[row][col] == 0;
    }

    // Explore all valid paths from the current cell.
    void backtrack(int row, int col, vector<vector<int>>& maze,
                   vector<vector<int>>& visited, string& path,
                   vector<string>& answer) {
        int n = maze.size();

        // Store the path after reaching the destination.
        if (row == n - 1 && col == n - 1) {
            answer.push_back(path);
            return;
        }

        // Try moves in D, L, R, U order.
        for (int move = 0; move < 4; move++) {
            int nextRow = row + deltaRow[move];
            int nextCol = col + deltaCol[move];

            // Continue only when the next cell is valid.
            if (canMove(nextRow, nextCol, maze, visited, n)) {
                visited[nextRow][nextCol] = 1;
                path.push_back(direction[move]);

                backtrack(nextRow, nextCol, maze, visited, path, answer);

                path.pop_back();
                visited[nextRow][nextCol] = 0;
            }
        }
    }

public:
    // Return all valid paths from top-left to bottom-right.
    vector<string> findPath(vector<vector<int>>& maze) {
        int n = maze.size();
        vector<string> answer;

        // No path exists when the maze or endpoints are blocked.
        if (n == 0 || maze[0][0] == 0 || maze[n - 1][n - 1] == 0) {
            return answer;
        }

        vector<vector<int>> visited(n, vector<int>(n, 0));
        string path;

        visited[0][0] = 1;
        backtrack(0, 0, maze, visited, path, answer);

        return answer;
    }
};

// Driver code
int main() {
    vector<vector<int>> maze = {
        {1, 0, 0, 0},
        {1, 1, 0, 1},
        {1, 1, 0, 0},
        {0, 1, 1, 1}
    };

    // instance for class Solution
    Solution sol;
    vector<string> answer = sol.findPath(maze);

    for (string pathValue : answer) {
        cout << pathValue << " ";
    }

    return 0;
}