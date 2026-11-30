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
        int secondLargest = 0;
        bool hasSecond = false;

        for (int index = 1; index < n; index++) {
            int current = nums[index];

            /*
             * A new maximum moves the previous
             * maximum into second place.
             */
            if (current > largest) {
                secondLargest = largest;
                largest = current;
                hasSecond = true;
            }

            /*
             * Values equal to largest are ignored
             * because the answer must be distinct.
             */
            else if (current < largest) {

                /*
                 * Keep the greatest valid value
                 * found below the current maximum.
                 */
                if (!hasSecond || current > secondLargest) {
                    secondLargest = current;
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