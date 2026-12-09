#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// Time Complexity:  O(N^2) to fill DP table + O(N) to backtrack = O(N^2)
// Space Complexity: O(N^2) for the 2D DP table (required for backtracking)
string printLPS(const string& s) {
    int n = s.size();
    vector<vector<int>> dp(n, vector<int>(n, 0));

    // Step 1: Fill the 2D DP table
    for (int i = 0; i < n; i++) {
        dp[i][i] = 1;
    }

    for (int i = n - 1; i >= 0; i--) {
        for (int j = i + 1; j < n; j++) {
            if (s[i] == s[j]) {
                dp[i][j] = 2 + dp[i + 1][j - 1];
            } else {
                dp[i][j] = max(dp[i + 1][j], dp[i][j - 1]);
            }
        }
    }

    // Step 2: Backtrack from dp[0][n - 1] to reconstruct the palindrome
    int len = dp[0][n - 1];
    string ans(len, ' ');

    int i = 0, j = n - 1;
    int left = 0, right = len - 1;

    while (i <= j) {
        if (i == j) {
            ans[left] = s[i]; // Single middle character
            break;
        }
        if (s[i] == s[j]) {
            ans[left] = s[i];
            ans[right] = s[j];
            i++;
            j--;
            left++;
            right--;
        } else if (dp[i + 1][j] > dp[i][j - 1]) {
            i++; // Move down (skip s[i])
        } else {
            j--; // Move left (skip s[j])
        }
    }

    return ans;
}

string printLCS(const string& s1, const string& s2) {
    int n = s1.size(), m = s2.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (s1[i - 1] == s2[j - 1]) {
                dp[i][j] = 1 + dp[i - 1][j - 1];
            } else {
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }

    // Backtrack from dp[n][m]
    string ans = "";
    int i = n, j = m;
    while (i > 0 && j > 0) {
        if (s1[i - 1] == s2[j - 1]) {
            ans.push_back(s1[i - 1]);
            i--;
            j--;
        } else if (dp[i - 1][j] > dp[i][j - 1]) {
            i--;
        } else {
            j--;
        }
    }
    reverse(ans.begin(), ans.end());
    return ans;
}

string printLPSViaLCS(const string& s) {
    string rev = s;
    reverse(rev.begin(), rev.end());
    return printLCS(s, rev);
}

int main() {
    string s = "bacbb";
    cout << "LPS: " << printLPS(s) << "\n"; // Outputs: "bcb" (or "bbb")
    return 0;
}