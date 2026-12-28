#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    int maxJump(vector<int>& stones) {
        int n = stones.size();
        int ans = stones[1] - stones[0];          // covers n == 2
        for (int i = 2; i < n; i++) {
            ans = max(ans, stones[i] - stones[i - 2]);
        }
        return ans;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<int> stones(n);
    for (int& x : stones) cin >> x;

    Solution sol;
    cout << sol.maxJump(stones) << '\n';
    return 0;
}