#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// ============================================================================
// Helper: Space-Optimized Longest Common Subsequence (LCS)
// Time Complexity:  O(n * m)
// Space Complexity: O(m)
// ============================================================================
int lcsOpt(const string& s1, const string& s2) {
    int n = s1.size(), m = s2.size();
    vector<int> prev(m + 1, 0), curr(m + 1, 0);

    for (int i = 1; i <= n; i++) {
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

// ============================================================================
// Minimum Insertions to Make a String Palindrome
// Formula: Length(s) - LPS(s), where LPS(s) = LCS(s, reverse(s))
// Time Complexity:  O(N^2) -> Runs N x N DP table
// Space Complexity: O(N)   -> Reversed string + two 1D DP rows of size N + 1
// ============================================================================
int minInsertionsToMakePalindrome(const string& s1) {
    string s2(s1.rbegin(), s1.rend());
    return s1.size() - lcsOpt(s1, s2);
}

int main() {
    cout << "Empty string: " << minInsertionsToMakePalindrome("") << "\n";       // 0
    cout << "\"zzazz\":      " << minInsertionsToMakePalindrome("zzazz") << "\n";  // 0
    cout << "\"mbadm\":      " << minInsertionsToMakePalindrome("mbadm") << "\n";  // 2
    cout << "\"leetcode\":   " << minInsertionsToMakePalindrome("leetcode") << "\n"; // 5

    return 0;
}