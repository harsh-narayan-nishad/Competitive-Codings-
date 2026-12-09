#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    /*
     * Checks whether a digit is valid for the given index.
     */
    bool isValidDigit(int index, int digit) {
        // If the index is even, only even digits are allowed here.
        if (index % 2 == 0) {
            return digit == 0 || digit == 2 || digit == 4 ||
                   digit == 6 || digit == 8;
        }

        // If the index is odd, only prime digits are allowed here.
        return digit == 2 || digit == 3 || digit == 5 || digit == 7;
    }

    /*
     * Tries every possible digit choice recursively
     * and counts the valid good strings.
     */
    // [Stack visualization] Current number of generateStrings frames
    // on the call stack, and the maximum it ever reached.
    int currentDepth = 0;
    int maxDepth = 0;

    // [Stack visualization] Prints the stack as a column of frames.
    void printStack(const string& action, int index, int n) {
        cout << string(currentDepth * 2, ' ') << action
             << " generateStrings(index=" << index << ", n=" << n << ")"
             << "   | stack size = " << currentDepth << endl;
    }

    long long generateStrings(int index, int n) {
        // [Stack visualization] A new frame is pushed on the call stack.
        currentDepth++;
        maxDepth = max(maxDepth, currentDepth);
        printStack("PUSH", index, n);

        // If all positions have been filled,
        // one valid string has been formed.
        if (index == n) {
            // [Stack visualization] This frame is popped on return.
            printStack("POP ", index, n);
            currentDepth--;
            return 1;
        }

        // This stores how many valid strings can be built
        // from the current position onward.
        long long totalWays = 0;

        for (int digit = 0; digit <= 9; digit++) {
            // Only continue with digits that satisfy
            // the rule for the current index.
            if (isValidDigit(index, digit)) {
                totalWays += generateStrings(index + 1, n);
            }
        }

        // [Stack visualization] This frame is popped on return.
        printStack("POP ", index, n);
        currentDepth--;
        return totalWays;
    }

public:
    /*
     * Counts good digit strings by trying all valid
     * digit choices recursively.
     */
    long long countGoodNumbers(int n) {
        long long result = generateStrings(0, n);

        // [Stack visualization] Peak stack depth = space complexity O(n).
        cout << "Max stack depth reached = " << maxDepth
             << " frames (n + 1 = " << n + 1 << ")" << endl;

        return result;
    }
};

// Driver code starts
int main() {
    int n = 4;

    Solution sol;
    cout << sol.countGoodNumbers(n) << endl;

    return 0;
}