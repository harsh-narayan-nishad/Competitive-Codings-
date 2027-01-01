//https://leetcode.com/problems/powx-n/description/
#include <iostream>
#include <iomanip>
using namespace std;

class Solution {
public:
    double myPow(double x, int n) {
        double ans = 1.0;
        long long nn = n;          // long long, so -2^31 can be negated safely
        if (nn < 0) nn = -nn;

        while (nn > 0) {
            if (nn % 2 == 1) {     // odd power: take one x out
                ans *= x;
                nn--;
            } else {               // even power: square the base, halve the power
                x *= x;
                nn /= 2;
            }
        }

        if (n < 0) ans = 1.0 / ans;
        return ans;
    }
};

int main() {
    double x;
    int n;

    cout << "Enter x and n: ";
    if (!(cin >> x >> n)) {
        cout << "Invalid input" << endl;
        return 1;
    }

    Solution sol;
    cout << fixed << setprecision(5) << sol.myPow(x, n) << endl;

    return 0;
}