#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int largestElement(const vector<int>& nums) {
        // The first element provides the initial valid candidate.
        int maxElement = nums[0];

        // Compare every remaining value with the largest found so far.
        for (int index = 1; index < nums.size(); index++) {
            if (nums[index] > maxElement) {
                maxElement = nums[index];
            }
        }

        return maxElement;
    }
};

int main() {
    vector<int> nums = {5, 2, 9, 1};

    Solution solution;
    cout << "Largest element: "
         << solution.largestElement(nums) << endl;

    return 0;
}