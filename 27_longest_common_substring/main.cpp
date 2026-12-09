#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// ============================================================================
// 1. PURE RECURSION (1-indexed)
// Time Complexity:  O(3^(n + m)) -> Each state branches into 3 recursive calls
// Space Complexity: O(n + m)     -> Recursion call stack depth
// ============================================================================
int solveRec(int i, int j, const string& s1, const string& s2, int& maxLen) {
    if (i == 0 || j == 0) return 0;

    // Explore all (i, j) pairs so no starting/ending point is missed
    solveRec(i - 1, j, s1, s2, maxLen);
    solveRec(i, j - 1, s1, s2, maxLen);

    if (s1[i - 1] == s2[j - 1]) {
        int curr = 1 + solveRec(i - 1, j - 1, s1, s2, maxLen);
        maxLen = max(maxLen, curr);
        return curr;
    }

    return 0; // Streak breaks on mismatch
}

int lcSubstrRec(const string& s1, const string& s2) {
    int n = s1.size(), m = s2.size();
    int maxLen = 0;
    solveRec(n, m, s1, s2, maxLen);
    return maxLen;
}

// ============================================================================
// 2. MEMOIZATION (Top-Down DP, 1-indexed)
// Time Complexity:  O(n * m)             -> Each (i, j) state computed once
// Space Complexity: O(n * m) + O(n + m)  -> 2D DP table + Recursion stack
// ============================================================================
int solveMemo(int i, int j, const string& s1, const string& s2,
              vector<vector<int>>& dp, int& maxLen) {
    if (i == 0 || j == 0) return 0;
    if (dp[i][j] != -1) return dp[i][j];

    // Ensure all subproblems are evaluated
    solveMemo(i - 1, j, s1, s2, dp, maxLen);
    solveMemo(i, j - 1, s1, s2, dp, maxLen);

    if (s1[i - 1] == s2[j - 1]) {
        dp[i][j] = 1 + solveMemo(i - 1, j - 1, s1, s2, dp, maxLen);
        maxLen = max(maxLen, dp[i][j]);
    } else {
        dp[i][j] = 0;
    }

    return dp[i][j];
}

int lcSubstrMemo(const string& s1, const string& s2) {
    int n = s1.size(), m = s2.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, -1));
    int maxLen = 0;
    solveMemo(n, m, s1, s2, dp, maxLen);
    return maxLen;
}

// ============================================================================
// 3. TABULATION (Bottom-Up DP)
// Time Complexity:  O(n * m)
// Space Complexity: O(n * m) -> Eliminates recursion stack overhead
// ============================================================================
int lcSubstrTab(const string& s1, const string& s2) {
    int n = s1.size(), m = s2.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
    int maxLen = 0;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (s1[i - 1] == s2[j - 1]) {
                dp[i][j] = 1 + dp[i - 1][j - 1];
                maxLen = max(maxLen, dp[i][j]);
            } else {
                dp[i][j] = 0;
            }
        }
    }
    return maxLen;
}

// ============================================================================
// 4. SPACE OPTIMIZATION + PRINTING THE ACTUAL SUBSTRING
// Time Complexity:  O(n * m)
// Space Complexity: O(m) -> Only needs previous and current rows
// ============================================================================
string printLCSubstrOpt(const string& s1, const string& s2) {
    int n = s1.size(), m = s2.size();
    vector<int> prev(m + 1, 0), curr(m + 1, 0);

    int maxLen = 0;
    int endIdx = 0; // Tracks where the longest substring ends in s1

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (s1[i - 1] == s2[j - 1]) {
                curr[j] = 1 + prev[j - 1];
                if (curr[j] > maxLen) {
                    maxLen = curr[j];
                    endIdx = i; // 1-based end index in s1
                }
            } else {
                curr[j] = 0; // Must reset curr[j] because curr is reused across rows
            }
        }
        prev = curr;
    }

    return s1.substr(endIdx - maxLen, maxLen);
}

int main() {
    string s1 = "abcdxyz";
    string s2 = "xyzabcd";

    cout << "Recursion Length:     " << lcSubstrRec(s1, s2) << "\n";
    cout << "Memoization Length:   " << lcSubstrMemo(s1, s2) << "\n";
    cout << "Tabulation Length:    " << lcSubstrTab(s1, s2) << "\n";
    cout << "Optimal Substring:    " << printLCSubstrOpt(s1, s2) << "\n"; // Outputs: "abcd"

    return 0;
}