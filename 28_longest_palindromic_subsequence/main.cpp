#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// ============================================================================
// 1. PURE RECURSION (0-indexed: n-1 -> 0, m-1 -> 0)
// Time Complexity:  O(2^(n + m)) -> Exponential branching on mismatches
// Space Complexity: O(n + m)     -> Recursion call stack depth
// ============================================================================
int solveRec(int i, int j, const string& s1, const string& s2) {
    if (i < 0 || j < 0) return 0;
    if (s1[i] == s2[j]) {
        return 1 + solveRec(i - 1, j - 1, s1, s2);
    }
    int skipS1 = solveRec(i - 1, j, s1, s2);
    int skipS2 = solveRec(i, j - 1, s1, s2);
    return max(skipS1, skipS2);
}

int lcsRec(const string& s1, const string& s2) {
    int n = s1.size(), m = s2.size();
    return solveRec(n - 1, m - 1, s1, s2);
}

// ============================================================================
// 2. MEMOIZATION - 0-INDEXED (n-1 -> 0, m-1 -> 0)
// Time Complexity:  O(n * m)             -> Each (i, j) state solved once
// Space Complexity: O(n * m) + O(n + m)  -> DP table + Recursion stack
// ============================================================================
int solveMemo(int i, int j, const string& s1, const string& s2, vector<vector<int>>& dp) {
    if (i < 0 || j < 0) return 0;
    if (dp[i][j] != -1) return dp[i][j];

    if (s1[i] == s2[j]) {
        return dp[i][j] = 1 + solveMemo(i - 1, j - 1, s1, s2, dp);
    }

    int skipS1 = solveMemo(i - 1, j, s1, s2, dp);
    int skipS2 = solveMemo(i, j - 1, s1, s2, dp);
    return dp[i][j] = max(skipS1, skipS2);
}

int lcsMemo(const string& s1, const string& s2) {
    int n = s1.size(), m = s2.size();
    vector<vector<int>> dp(n, vector<int>(m, -1));
    return solveMemo(n - 1, m - 1, s1, s2, dp);
}

// ============================================================================
// 3. MEMOIZATION - SHIFTED 1-INDEXED (n -> 0, m -> 0)
// Note: Shifting indices by +1 avoids negative base cases, making it easy to convert to Tabulation.
// Time Complexity:  O(n * m)
// Space Complexity: O(n * m) + O(n + m)
// ============================================================================
int solveMemoShifted(int i, int j, const string& s1, const string& s2, vector<vector<int>>& dp) {
    if (i == 0 || j == 0) return 0;
    if (dp[i][j] != -1) return dp[i][j];

    if (s1[i - 1] == s2[j - 1]) {
        return dp[i][j] = 1 + solveMemoShifted(i - 1, j - 1, s1, s2, dp);
    }

    int skipS1 = solveMemoShifted(i - 1, j, s1, s2, dp);
    int skipS2 = solveMemoShifted(i, j - 1, s1, s2, dp);
    return dp[i][j] = max(skipS1, skipS2);
}

int lcsMemoShifted(const string& s1, const string& s2) {
    int n = s1.size(), m = s2.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, -1));
    return solveMemoShifted(n, m, s1, s2, dp);
}

// ============================================================================
// 4. TABULATION (Bottom-Up DP)
// Time Complexity:  O(n * m)
// Space Complexity: O(n * m) -> Eliminates recursion stack overhead
// ============================================================================
int lcsTab(const string& s1, const string& s2) {
    int n = s1.size(), m = s2.size();
    // Initializing with 0 automatically handles the base cases (row 0 and col 0)
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

    for (int i = 1; i <= n; i++) {         //  loop up to n (length of s1)
        for (int j = 1; j <= m; j++) {     // Loop up to m (length of s2)
            if (s1[i - 1] == s2[j - 1]) {
                dp[i][j] = 1 + dp[i - 1][j - 1];
            } else {
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }
    return dp[n][m];
}

// ============================================================================
// 5. SPACE OPTIMIZATION (Two 1D Rows)
// Time Complexity:  O(n * m)
// Space Complexity: O(m) -> Only stores previous and current rows of size m + 1
// ============================================================================
int lcsOpt(const string& s1, const string& s2) {
    int n = s1.size(), m = s2.size();
    vector<int> prev(m + 1, 0), curr(m + 1, 0);

    for (int i = 1; i <= n; i++) {         // Fixed: loop up to n
        for (int j = 1; j <= m; j++) {
            if (s1[i - 1] == s2[j - 1]) {
                curr[j] = 1 + prev[j - 1];
            } else {
                curr[j] = max(prev[j], curr[j - 1]);
            }
        }
        prev = curr;
    }
    return prev[m];
}

int main() {
    string s1 = "bacbb";
    string s2 = s1;
    reverse(s2.begin(),s2.end());

    cout << "Recursion:          " << lcsRec(s1, s2) << "\n";
    cout << "Memoization (0-idx):" << lcsMemo(s1, s2) << "\n";
    cout << "Memoization (1-idx):" << lcsMemoShifted(s1, s2) << "\n";
    cout << "Tabulation:         " << lcsTab(s1, s2) << "\n";
    cout << "Space Optimized:    " << lcsOpt(s1, s2) << "\n";

    return 0;
}