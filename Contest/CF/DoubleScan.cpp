#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;

    while (T--) {
        int N, X;
        cin >> N >> X;

        vector<int> A(N);
        for (int &a : A) cin >> a;

        int s = accumulate(A.begin(), A.end(), 0);
        int c = count(A.begin(), A.end(), X - s);

        cout << (c == 1 ? "YES" : "NO") << '\n';
    }
    return 0;
}