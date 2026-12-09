#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// ============================================================================
// 1. PURE RECURSION
// Time Complexity:  O(2^N) -> Each mismatch branches into 2 calls; depth is N
// Space Complexity: O(N)   -> Recursion call stack depth
// ============================================================================
int solveRec(int i, int j, const string& s) {
    if (i > j) return 0;
    if (i == j) return 1;

    if (s[i] == s[j]) {
        return 2 + solveRec(i + 1, j - 1, s);
    }

    return max(solveRec(i + 1, j, s), solveRec(i, j - 1, s));
}

int lpsRec(const string& s) {
    return solveRec(0, s.size() - 1, s);
}

// ============================================================================
// 2. MEMOIZATION (Top-Down DP)
// Time Complexity:  O(N^2)          -> Only valid (i, j) pairs with i <= j solved once
// Space Complexity: O(N^2) + O(N)   -> 2D DP table + Recursion stack
// ============================================================================
int solveMemo(int i, int j, const string& s, vector<vector<int>>& dp) {
    if (i > j) return 0;
    if (i == j) return 1;
    if (dp[i][j] != -1) return dp[i][j];

    if (s[i] == s[j]) {
        return dp[i][j] = 2 + solveMemo(i + 1, j - 1, s, dp);
    }

    return dp[i][j] = max(solveMemo(i + 1, j, s, dp), solveMemo(i, j - 1, s, dp));
}

int lpsMemo(const string& s) {
    int n = s.size();
    vector<vector<int>> dp(n, vector<int>(n, -1));
    return solveMemo(0, n - 1, s, dp);
}

// ============================================================================
// 3. TABULATION (Bottom-Up DP)
// Note: Because dp[i][j] depends on dp[i + 1][...], 'i' loops backwards (n-1 -> 0)
//       and 'j' loops forwards (i + 1 -> n-1).
// Time Complexity:  O(N^2)
// Space Complexity: O(N^2)
// ============================================================================
int lpsTab(const string& s) {
    int n = s.size();
    vector<vector<int>> dp(n, vector<int>(n, 0));

    // Base case: every single character is a palindrome of length 1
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
    return dp[0][n - 1];
}

// ============================================================================
// 4. SPACE OPTIMIZATION (Two 1D Rows)
// Time Complexity:  O(N^2)
// Space Complexity: O(N) -> prev represents row (i + 1), curr represents row (i)
// ============================================================================
int lpsOpt(const string& s) {
    int n = s.size();
    vector<int> prev(n, 0), curr(n, 0);

    for (int i = n - 1; i >= 0; i--) {
        curr[i] = 1; // Base case: dp[i][i] = 1
        for (int j = i + 1; j < n; j++) {
            if (s[i] == s[j]) {
                curr[j] = 2 + prev[j - 1];
            } else {
                curr[j] = max(prev[j], curr[j - 1]);
            }
        }
        prev = curr;
    }
    return prev[n - 1];
}

int main() {
    string s = "bacbb";

    cout << "Recursion:       " << lpsRec(s) << "\n";
    cout << "Memoization:     " << lpsMemo(s) << "\n";
    cout << "Tabulation:      " << lpsTab(s) << "\n";
    cout << "Space Optimized: " << lpsOpt(s) << "\n"; // Outputs: 3

    return 0;
}