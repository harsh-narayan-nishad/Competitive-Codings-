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

        int largest = nums[0];

        // First pass finds the largest value.
        for (int index = 1; index < n; index++) {
            if (nums[index] > largest) {
                largest = nums[index];
            }
        }

        int secondLargest = 0;
        bool hasSecond = false;

        /*
         * Only values smaller than largest
         * can be valid second-largest values.
         */
        for (int num : nums) {
            if (num < largest) {

                /*
                 * Keep the greatest valid value
                 * found below the maximum.
                 */
                if (!hasSecond || num > secondLargest) {
                    secondLargest = num;
                    hasSecond = true;
                }
            }
        }

        // No valid candidate was found.
        if (!hasSecond) {
            return -1;
        }

        return secondLargest;
    }
};

int main() {
    vector<int> nums = {8, 8, 5, 3, 5};

    Solution solution;
    cout << solution.secondLargest(nums) << endl;

    return 0;
}