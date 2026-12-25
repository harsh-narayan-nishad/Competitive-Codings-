#include <bits/stdc++.h>
using namespace std;

int prefixSum(vector<int>& arr, int n) {
    vector<int> prefix(n);
    prefix[0] = arr[0];

    for (int i = 1; i < n; i++) {
        prefix[i] = prefix[i - 1] + arr[i];
    }

    return prefix[n - 1]; // Return the last element of the prefix sum array
}

int main() {
    vector<int> arr = {1, 2, 3, 4, 5};
    int n = arr.size();

    int totalSum = prefixSum(arr, n);
    cout << "Total Sum: " << totalSum << endl;

    return 0;
}