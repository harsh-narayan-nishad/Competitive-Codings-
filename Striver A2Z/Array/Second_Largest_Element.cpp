#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int secondLargest(vector<int>& nums) {
        int n = nums.size();

        /*
         * At least two values are needed
         * to have a distinct second largest.
         */
        if (n < 2) {
            return -1;
        }

        vector<int> sortedNums = nums;
        sort(sortedNums.begin(), sortedNums.end());

        int largest = sortedNums[n - 1];

        /*
         * Move backward until a value smaller
         * than the maximum is found.
         */
        for (int index = n - 2; index >= 0; index--) {

            /*
             * The first smaller value is the
             * second-largest distinct element.
             */
            if (sortedNums[index] < largest) {
                return sortedNums[index];
            }
        }

        // No second-largest distinct value exists.
        return -1;
    }
};

int main() {
    vector<int> nums = {8, 8, 5, 3, 5};

    Solution solution;
    cout << solution.secondLargest(nums) << endl;

    return 0;
}