#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class Solution {
    vector<vector<int>> dp;

    bool solve(const vector<int>& stones, int idx, int jump) {
        int n = stones.size();
        if (idx == n - 1) return true;
        if (dp[idx][jump] != -1) return dp[idx][jump];

        for (int k = -1; k <= 1; k++) {
            int next = jump + k;
            if (next <= 0) continue;

            long long pos = (long long)stones[idx] + next;
            auto it = lower_bound(stones.begin() + idx + 1, stones.end(), pos);
            if (it == stones.end() || *it != pos) continue;

            int finx = it - stones.begin();
            if (solve(stones, finx, next)) return dp[idx][jump] = true;
        }
        return dp[idx][jump] = false;
    }

public:
    bool canCross(vector<int>& stones) {
        int n = stones.size();
        dp.assign(n, vector<int>(n + 1, -1));
        return solve(stones, 0, 0);
    }
};

int main() {
    int n;
    if (!(cin >> n) || n <= 0) return 0;

    vector<int> stones(n);
    for (int& x : stones) cin >> x;

    Solution sol;
    cout << (sol.canCross(stones) ? "true" : "false") << endl;
    return 0;
}