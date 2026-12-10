#include <bits/stdc++.h>
using namespace std;

/*
 * LeetCode 72: Edit Distance (Levenshtein Distance)
 * ------------------------------------------------
 * Given two strings word1 and word2, return the minimum number of operations
 * required to convert word1 to word2.
 *
 * Permitted operations (each costs 1):
 *   1. Insert a character
 *   2. Delete a character
 *   3. Replace a character
 *
 * Example: word1 = "horse", word2 = "ros" -> Output: 3
 *   horse -> rorse (replace 'h' with 'r')
 *   rorse -> rose  (remove 'r')
 *   rose  -> ros   (remove 'e')
 */


// 1. PURE RECURSION (1-based shifted indexing)
// Time Complexity:  O(3^max(n, m)) — exponential branching (TLE on large inputs)
// Space Complexity: O(n + m) — auxiliary recursion call stack depth

int solveRec(int i, int j, string& word1, string& word2) {
    if (i == 0) return j; // Insert remaining j characters of word2
    if (j == 0) return i; // Delete remaining i characters of word1

    // Characters match: no operation needed, move both pointers back
    if (word1[i - 1] == word2[j - 1]) {
        return solveRec(i - 1, j - 1, word1, word2);
    }

    // Mismatch: explore all 3 operations and take the minimum
    int insertOp  = 1 + solveRec(i, j - 1, word1, word2);
    int deleteOp  = 1 + solveRec(i - 1, j, word1, word2);
    int replaceOp = 1 + solveRec(i - 1, j - 1, word1, word2);

    return min({insertOp, deleteOp, replaceOp});
}

int minDistanceRec(string word1, string word2) {
    return solveRec(word1.size(), word2.size(), word1, word2);
}

// 2. MEMOIZATION (Top-Down DP)
// Time Complexity:  O(n * m) — each state (i, j) is computed at most once
// Space Complexity: O(n * m) + O(n + m) — 2D dp table + recursion stack

int solveMemo(int i, int j, string& word1, string& word2, vector<vector<int>>& dp) {
    if (i == 0) return j;
    if (j == 0) return i;

    if (dp[i][j] != -1) return dp[i][j];

    // Fixed: call solveMemo (not solveRec) and store result in dp[i][j]
    if (word1[i - 1] == word2[j - 1]) {
        return dp[i][j] = solveMemo(i - 1, j - 1, word1, word2, dp);
    }

    int insertOp  = 1 + solveMemo(i, j - 1, word1, word2, dp);
    int deleteOp  = 1 + solveMemo(i - 1, j, word1, word2, dp);
    int replaceOp = 1 + solveMemo(i - 1, j - 1, word1, word2, dp);

    return dp[i][j] = min({insertOp, deleteOp, replaceOp});
}

int minDistanceMemo(string word1, string word2) {
    int n = word1.size();
    int m = word2.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, -1));
    return solveMemo(n, m, word1, word2, dp);
}

// 3. TABULATION (Bottom-Up DP)
// Time Complexity:  O(n * m) — nested loops over n and m
// Space Complexity: O(n * m) — 2D dp table (eliminates recursion stack)

int minDistanceTab(string& word1, string& word2) {
    int n = word1.size();
    int m = word2.size();

    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

    // Base cases
    for (int i = 0; i <= n; i++) dp[i][0] = i;
    for (int j = 0; j <= m; j++) dp[0][j] = j;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (word1[i - 1] == word2[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1];
            } else {
                int insertOp  = 1 + dp[i][j - 1];     // Left
                int deleteOp  = 1 + dp[i - 1][j];     // Up
                int replaceOp = 1 + dp[i - 1][j - 1]; // Diagonal
                dp[i][j] = min({insertOp, deleteOp, replaceOp});
            }
        }
    }

    return dp[n][m];
}


// 4A. SPACE OPTIMIZED — TWO ROWS (prev, curr)
// Time Complexity:  O(n * m)
// Space Complexity: O(m) — two 1D arrays of size m + 1

int minDistanceOptTwoRows(string& word1, string& word2) {
    int n = word1.size();
    int m = word2.size();

    vector<int> prev(m + 1, 0), curr(m + 1, 0);

    for (int j = 0; j <= m; j++) prev[j] = j;

    for (int i = 1; i <= n; i++) {
        curr[0] = i; // Base case for column 0 of current row
        for (int j = 1; j <= m; j++) {
            if (word1[i - 1] == word2[j - 1]) {
                curr[j] = prev[j - 1];
            } else {
                int insertOp  = 1 + curr[j - 1]; // Left
                int deleteOp  = 1 + prev[j];     // Up
                int replaceOp = 1 + prev[j - 1]; // Diagonal
                curr[j] = min({insertOp, deleteOp, replaceOp});
            }
        }
        prev = curr;
    }

    return prev[m];
}

// 4B. OPTIMAL SPACE — SINGLE ROW + 1 DIAGONAL VARIABLE
// Time Complexity:  O(n * m)
// Space Complexity: O(m) — single 1D array of size m + 1 (no row copying)

int minDistanceOptimal(string& word1, string& word2) {
    int n = word1.size();
    int m = word2.size();

    vector<int> dp(m + 1, 0);
    for (int j = 0; j <= m; j++) dp[j] = j;

    for (int i = 1; i <= n; i++) {
        int prevDiag = dp[0]; // Stores dp[i - 1][j - 1]
        dp[0] = i;

        for (int j = 1; j <= m; j++) {
            int temp = dp[j]; // Save dp[i - 1][j] before overwriting
            if (word1[i - 1] == word2[j - 1]) {
                dp[j] = prevDiag;
            } else {
                int insertOp  = 1 + dp[j - 1]; // Left
                int deleteOp  = 1 + dp[j];     // Up
                int replaceOp = 1 + prevDiag;  // Diagonal
                dp[j] = min({insertOp, deleteOp, replaceOp});
            }
            prevDiag = temp;
        }
    }

    return dp[m];
}

int main() {
    string word1 = "horse";
    string word2 = "ros";

    cout << "Recursion:        " << minDistanceRec(word1, word2) << "\n";
    cout << "Memoization:      " << minDistanceMemo(word1, word2) << "\n";
    cout << "Tabulation:       " << minDistanceTab(word1, word2) << "\n";
    cout << "Opt (Two Rows):   " << minDistanceOptTwoRows(word1, word2) << "\n";
    cout << "Optimal (1 Row):  " << minDistanceOptimal(word1, word2) << "\n";

    return 0;
}