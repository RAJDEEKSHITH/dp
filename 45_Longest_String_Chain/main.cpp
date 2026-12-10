#include <bits/stdc++.h>
using namespace std;

/*
 * LeetCode 1048: Longest String Chain
 * -----------------------------------
 * Given an array of words where each word consists of lowercase English letters,
 * wordA is a predecessor of wordB if and only if we can insert exactly one
 * letter anywhere in wordA without changing the order of the other characters
 * to make it equal to wordB.
 *
 * Return the length of the longest possible word chain.
 *
 * Example 1: words = ["a","b","ba","bca","bda","bdca"] -> Output: 4 ("a" -> "ba" -> "bda" -> "bdca")
 * Example 2: words = ["xbc","pcxbcf","xb","cxbc","pcxbc"] -> Output: 5 ("xb" -> "xbc" -> "cxbc" -> "pcxbc" -> "pcxbcf")
 */


// Helper: Returns true if 'shorter' can become 'longer' by inserting 1 character
bool isPredecessor(const string& shorter, const string& longer) {
    // Must differ in length by exact 1
    if (longer.size() != shorter.size() + 1) return false;

    int shortIdx = 0;
    int longIdx = 0;

    while (longIdx < longer.size()) {
        if (shortIdx < shorter.size() && shorter[shortIdx] == longer[longIdx]) {
            shortIdx++;
            longIdx++;
        } else {
            // Skip the single extra character in 'longer'
            longIdx++;
        }
    }

    // Valid only if every character in 'shorter' was matched
    return shortIdx == shorter.size();
}


// LONGEST STRING CHAIN — SORT BY LENGTH + 1D DP
// Time Complexity:  O(n log n + n^2 * L) — sorting + nested loops * string check (L <= 16)
// Space Complexity: O(n) — 1D dp array (plus O(log n) sort stack)
bool compareByLength(const string& a, const string& b) {
    return a.size() < b.size();
}

int longestStrChain(vector<string>& words) {
    int n = words.size();
    if (n == 0) return 0;

    // Step 1: Sort words in ascending order of length
    sort(words.begin(), words.end(), compareByLength);

    // dp[idx] = length of longest string chain ending at words[idx]
    vector<int> dp(n, 1);
    int maxChain = 1;

    // Step 2: Standard 1D LIS-style DP
    for (int idx = 0; idx < n; idx++) {
        for (int prevIdx = 0; prevIdx < idx; prevIdx++) {
            if (isPredecessor(words[prevIdx], words[idx]) && 1 + dp[prevIdx] > dp[idx]) {
                dp[idx] = 1 + dp[prevIdx];
            }
        }
        maxChain = max(maxChain, dp[idx]);
    }

    return maxChain;
}

int main() {
    vector<string> words = {"a", "b", "ba", "bca", "bda", "bdca"};
    cout << "Longest String Chain: " << longestStrChain(words) << "\n"; // Output: 4

    return 0;
}