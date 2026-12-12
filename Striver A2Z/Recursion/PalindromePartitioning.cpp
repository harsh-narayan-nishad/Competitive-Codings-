#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    // Check if s[left...right] is a palindrome.
    bool isPalindrome(string& s, int left, int right) {
        while (left < right) {
            if (s[left] != s[right]) {
                return false;
            }
            left++;
            right--;
        }
        return true;
    }

    // Generate palindrome partitions from start.
    void backtrack(
        int start,
        string& s,
        vector<string>& current,
        vector<vector<string>>& answer
    ) {
        // Reached the end, so store the partition.
        if (start == s.size()) {
            answer.push_back(current);
            return;
        }

        // Try every possible substring.
        for (int end = start; end < s.size(); end++) {
            if (isPalindrome(s, start, end)) {

                // Choose the palindrome substring.
                current.push_back(s.substr(start, end - start + 1));

                // Explore the remaining string.
                backtrack(end + 1, s, current, answer);

                // Undo the choice for the next partition.
                current.pop_back();
            }
        }
    }

public:
    // Return all palindrome partitions.
    vector<vector<string>> partition(string s) {
        vector<vector<string>> answer;
        vector<string> current;

        backtrack(0, s, current, answer);
        return answer;
    }
};

// Driver code.
int main() {
    string s = "aab";

    Solution solution;
    vector<vector<string>> answer = solution.partition(s);

    for (auto partition : answer) {
        cout << "[";
        for (int index = 0; index < partition.size(); index++) {
            if (index > 0) cout << ", ";
            cout << partition[index];
        }
        cout << "] ";
    }

    return 0;
}