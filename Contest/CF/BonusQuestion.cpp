#include <bits/stdc++.h>
using namespace std;

int getScore(const string &s) {
    return count(s.begin(), s.end(), '1');
}

// remember which questions this student got wrong
void addWrong(const string &s, vector<int> &gain) {
    for (int j = 0; j < s.size(); j++)
        if (s[j] == '0') gain[j]++;
}

int solve() {
    int N, M, K;
    cin >> N >> M >> K;

    int passed = 0;            // already passing without bonus
    vector<int> gain(M, 0);    // extra passes if question j is the bonus
    string s;

    while (N--) {
        cin >> s;
        int score = getScore(s);

        if (score >= K)
            passed++;
        else if (score == K - 1)   // one mark short
            addWrong(s, gain);
    }

    return passed + *max_element(gain.begin(), gain.end());
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--)
        cout << solve() << '\n';
}