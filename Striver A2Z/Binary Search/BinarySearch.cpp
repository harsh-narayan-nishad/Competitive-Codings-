#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Function to search for x using linear search 
    int linearSearch(vector<int>& arr, int x) {
        int n = arr.size();
        
        // Loop through every element of the array sequentially 
        for (int i = 0; i < n; i++) {
            // Check if the current element matches the target 
            if (arr[i] == x) {
                // Return the index where the match is found 
                return i;
            }
        }
        
        // Return -1 if the target is not found in the array 
        return -1;
    }
};

// Driver code to test the linear search implementation 
int main() {
    Solution solver;
    vector<int> arr = {1, 3, 5, 7, 9, 11};
    int x = 7;
    
    int result = solver.linearSearch(arr, x);
    
    cout << "Index of " << x << ": " << result << endl;
    return 0;
}
