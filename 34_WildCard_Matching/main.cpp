#include <bits/stdc++.h>
using namespace std;

/*
 * LeetCode 44: Wildcard Matching
 * ------------------------------
 * Given an input string (s) and a pattern (p), implement wildcard pattern
 * matching with support for '?' and '*' where:
 *   - '?' Matches any single character.
 *   - '*' Matches any sequence of characters (including the empty sequence).
 *
 * The matching should cover the entire input string (not partial).
 *
 * Example 1: s = "aa", p = "a"  -> Output: false
 * Example 2: s = "aa", p = "*"  -> Output: true
 * Example 3: s = "cb", p = "?a" -> Output: false
 */


// 1. PURE RECURSION (1-based shifted indexing)
// Time Complexity:  O(2^(n + m)) — exponential branching on '*' (TLE)
// Space Complexity: O(n + m) — auxiliary recursion call stack depth

bool solveRec(int i, int j, string& s, string& p) {
    // 1. Both string and pattern are exhausted -> Match
    if (i == 0 && j == 0) return true;

    // 2. Pattern is exhausted, but string still has characters -> No match
    if (i > 0 && j == 0) return false;

    // 3. String is exhausted, pattern still has characters ->
    //    Valid ONLY if every remaining character in p[0..j-1] is '*'
    if (i == 0 && j > 0) {
        for (int idx = 1; idx <= j; idx++) {
            if (p[idx - 1] != '*') return false;
        }
        return true;
    }

    // 4. Characters match directly OR pattern has '?'
    if (s[i - 1] == p[j - 1] || p[j - 1] == '?') {
        return solveRec(i - 1, j - 1, s, p);
    }

    // 5. Pattern has '*' -> match 0 chars (j - 1) OR match 1+ chars (i - 1)
    if (p[j - 1] == '*') {
        return solveRec(i, j - 1, s, p) || solveRec(i - 1, j, s, p);
    }

    // 6. Hard mismatch
    return false;
}

bool isMatchRec(string s, string p) {
    return solveRec(s.size(), p.size(), s, p);
}


// 2. MEMOIZATION (Top-Down DP)
// Time Complexity:  O(n * m) — each state (i, j) is computed at most once
// Space Complexity: O(n * m) + O(n + m) — 2D int dp table + recursion stack

bool solveMemo(int i, int j, string& s, string& p, vector<vector<int>>& dp) {
    if (i == 0 && j == 0) return true;
    if (i > 0 && j == 0) return false;

    if (i == 0 && j > 0) {
        for (int idx = 1; idx <= j; idx++) {
            if (p[idx - 1] != '*') return false;
        }
        return true;
    }

    if (dp[i][j] != -1) return dp[i][j];

    if (s[i - 1] == p[j - 1] || p[j - 1] == '?') {
        return dp[i][j] = solveMemo(i - 1, j - 1, s, p, dp);
    }

    if (p[j - 1] == '*') {
        return dp[i][j] = solveMemo(i, j - 1, s, p, dp) || solveMemo(i - 1, j, s, p, dp);
    }

    return dp[i][j] = false;
}

bool isMatchMemo(string s, string p) {
    int n = s.size(), m = p.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, -1));
    return solveMemo(n, m, s, p, dp);
}


// 3. TABULATION (Bottom-Up DP)
// Time Complexity:  O(n * m) — nested loops over n and m
// Space Complexity: O(n * m) — 2D bool dp table (eliminates recursion stack)

bool isMatchTab(string& s, string& p) {
    int n = s.size(), m = p.size();
    vector<vector<bool>> dp(n + 1, vector<bool>(m + 1, false));

    // Base case 1: empty string matches empty pattern
    dp[0][0] = true;

    // Base case 2: column 0 (i > 0, j == 0) stays false by default

    // Base case 3: row 0 (i == 0, j > 0) is true only for leading '*'s
    for (int j = 1; j <= m; j++) {
        if (p[j - 1] == '*') {
            dp[0][j] = dp[0][j - 1];
        } else {
            break;
        }
    }

    // Literal translation of memoization (works, just slower: O(m^2))
    // for (int j = 1; j <= m; j++) {
    //     bool allStars = true;
    //     for (int idx = 1; idx <= j; idx++) {
    //         if (p[idx - 1] != '*') {
    //             allStars = false;
    //             break;
    //         }
    //     }
    //     dp[0][j] = allStars;
    // }

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (s[i - 1] == p[j - 1] || p[j - 1] == '?') {
                dp[i][j] = dp[i - 1][j - 1]; // Diagonal
            } else if (p[j - 1] == '*') {
                dp[i][j] = dp[i][j - 1] || dp[i - 1][j]; // Left || Up
            }
        }
    }

    return dp[n][m];
}


// 4A. SPACE OPTIMIZED — TWO ROWS (prev, curr)
// Time Complexity:  O(n * m)
// Space Complexity: O(m) — two 1D bool arrays of size m + 1

bool isMatchOptTwoRows(string& s, string& p) {
    int n = s.size(), m = p.size();
    vector<bool> prev(m + 1, false), curr(m + 1, false);

    // Base case: row 0
    prev[0] = true;
    for (int j = 1; j <= m; j++) {
        if (p[j - 1] == '*') {
            prev[j] = prev[j - 1];
        } else {
            break;
        }
    }

    for (int i = 1; i <= n; i++) {
        curr[0] = false; // Base case: non-empty string cannot match empty pattern
        for (int j = 1; j <= m; j++) {
            if (s[i - 1] == p[j - 1] || p[j - 1] == '?') {
                curr[j] = prev[j - 1]; // Diagonal
            } else if (p[j - 1] == '*') {
                curr[j] = curr[j - 1] || prev[j]; // Left || Up
            } else {
                curr[j] = false; // Must explicitly reset since curr is reused
            }
        }
        prev = curr;
    }

    return prev[m];
}


// 4B. OPTIMAL SPACE — SINGLE ROW + 1 DIAGONAL VARIABLE
// Time Complexity:  O(n * m)
// Space Complexity: O(m) — single 1D bool array of size m + 1

bool isMatchOptimal(string& s, string& p) {
    int n = s.size(), m = p.size();
    vector<bool> dp(m + 1, false);

    // Base case: row 0
    dp[0] = true;
    for (int j = 1; j <= m; j++) {
        if (p[j - 1] == '*') {
            dp[j] = dp[j - 1];
        } else {
            break;
        }
    }

    for (int i = 1; i <= n; i++) {
        bool prevDiag = dp[0]; // Stores dp[i - 1][j - 1]
        dp[0] = false;         // Update column 0 for current row i

        for (int j = 1; j <= m; j++) {
            bool temp = dp[j]; // Save dp[i - 1][j] before overwriting
            if (s[i - 1] == p[j - 1] || p[j - 1] == '?') {
                dp[j] = prevDiag; // Diagonal
            } else if (p[j - 1] == '*') {
                dp[j] = dp[j - 1] || dp[j]; // Left || Up
            } else {
                dp[j] = false; // Hard mismatch
            }
            prevDiag = temp;
        }
    }

    return dp[m];
}

int main() {
    string s = "adceb";
    string p = "*a*b";

    cout << boolalpha;
    cout << "Recursion:        " << isMatchRec(s, p) << "\n";
    cout << "Memoization:      " << isMatchMemo(s, p) << "\n";
    cout << "Tabulation:       " << isMatchTab(s, p) << "\n";
    cout << "Opt (Two Rows):   " << isMatchOptTwoRows(s, p) << "\n";
    cout << "Optimal (1 Row):  " << isMatchOptimal(s, p) << "\n";

    return 0;
}