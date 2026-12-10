#include <bits/stdc++.h>
using namespace std;

/*
 * LeetCode 300: Longest Increasing Subsequence (LIS)
 * --------------------------------------------------
 * Given an integer array nums, return the length of the longest strictly
 * increasing subsequence.
 *
 * Example 1: nums = [10, 9, 2, 5, 3, 7, 101, 18] -> Output: 4 ([2, 3, 7, 101])
 * Example 2: nums = [0, 1, 0, 3, 2, 3]          -> Output: 4 ([0, 1, 2, 3])
 */


// 1. PURE RECURSION
// Time Complexity:  O(2^n) — two choices (take / notTake) at every index (TLE)
// Space Complexity: O(n) — auxiliary recursion call stack depth

int solveRec(int idx, int prevIdx, vector<int>& nums) {
    // Base case: no elements left
    if (idx == nums.size()) return 0;

    // Option 1: Skip current element
    int notTake = solveRec(idx + 1, prevIdx, nums);

    // Option 2: Pick current element (must be strictly greater than prevIdx)
    int take = 0;
    if (prevIdx == -1 || nums[idx] > nums[prevIdx]) {
        take = 1 + solveRec(idx + 1, idx, nums);
    }

    return max(take, notTake);
}

int lengthOfLISRec(vector<int>& nums) {
    return solveRec(0, -1, nums);
}


// 2. MEMOIZATION (Top-Down DP with Coordinate Shift on prevIdx)
// Time Complexity:  O(n^2) — n * (n + 1) states, each computed once
// Space Complexity: O(n^2) + O(n) — 2D dp table + recursion stack

int solveMemo(int idx, int prevIdx, vector<int>& nums, vector<vector<int>>& dp) {
    if (idx == nums.size()) return 0;

    // Shift prevIdx by +1 ONLY when accessing dp (so -1 becomes 0)
    if (dp[idx][prevIdx + 1] != -1) return dp[idx][prevIdx + 1];

    // Option 1: Skip current element
    int notTake = solveMemo(idx + 1, prevIdx, nums, dp);

    // Option 2: Pick current element
    int take = 0;
    if (prevIdx == -1 || nums[idx] > nums[prevIdx]) {
        take = 1 + solveMemo(idx + 1, idx, nums, dp);
    }

    return dp[idx][prevIdx + 1] = max(take, notTake);
}

int lengthOfLISMemo(vector<int>& nums) {
    int n = nums.size();
    // n rows (idx: 0..n-1), n + 1 columns (prevIdx + 1: 0..n)
    vector<vector<int>> dp(n, vector<int>(n + 1, -1));
    return solveMemo(0, -1, nums, dp);
}


// 3. TABULATION (Bottom-Up DP)
// Time Complexity:  O(n^2) — two nested loops
// Space Complexity: O(n^2) — 2D dp table (eliminates recursion stack)

int lengthOfLISTab(vector<int>& nums) {
    int n = nums.size();
    // n + 1 rows so row n acts as the base case (all 0s)
    vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));

    for (int idx = n - 1; idx >= 0; idx--) {
        for (int prevIdx = idx - 1; prevIdx >= -1; prevIdx--) {
            // Option 1: Skip current element (shifted column: prevIdx + 1)
            int notTake = dp[idx + 1][prevIdx + 1];

            // Option 2: Pick current element (new prevIdx is idx -> shifted column: idx + 1)
            int take = 0;
            if (prevIdx == -1 || nums[idx] > nums[prevIdx]) {
                take = 1 + dp[idx + 1][idx + 1];
            }

            dp[idx][prevIdx + 1] = max(take, notTake);
        }
    }

    // Answer for (idx = 0, prevIdx = -1) lives at dp[0][-1 + 1] = dp[0][0]
    return dp[0][0];
}


// 4A. SPACE OPTIMIZED — TWO ROWS (nextRow, currRow)
// Time Complexity:  O(n^2) — two nested loops
// Space Complexity: O(n) — two 1D vectors of size n + 1

int lengthOfLISOpt(vector<int>& nums) {
    int n = nums.size();
    // nextRow represents dp[idx + 1], currRow represents dp[idx]
    vector<int> nextRow(n + 1, 0), currRow(n + 1, 0);

    for (int idx = n - 1; idx >= 0; idx--) {
        for (int prevIdx = idx - 1; prevIdx >= -1; prevIdx--) {
            int notTake = nextRow[prevIdx + 1];

            int take = 0;
            if (prevIdx == -1 || nums[idx] > nums[prevIdx]) {
                take = 1 + nextRow[idx + 1];
            }

            currRow[prevIdx + 1] = max(take, notTake);
        }
        // Shift current row to become nextRow for the preceding index
        nextRow = currRow;
    }

    return nextRow[0];
}


// 4B. SPACE OPTIMIZED — SINGLE 1D DP (Clean & Reconstructible)
// Time Complexity:  O(n^2) — two nested loops
// Space Complexity: O(n) — single 1D array, zero coordinate shifting

int lengthOfLISClean(vector<int>& nums) {
    int n = nums.size();
    if (n == 0) return 0;

    // dp[idx] = length of the LIS ending at index idx
    vector<int> dp(n, 1); // Every element alone has LIS = 1
    int maxLis = 1;

    for (int idx = 0; idx < n; idx++) {
        for (int prevIdx = 0; prevIdx < idx; prevIdx++) {
            if (nums[prevIdx] < nums[idx]) {
                dp[idx] = max(dp[idx], 1 + dp[prevIdx]);
            }
        }
        maxLis = max(maxLis, dp[idx]);
    }

    return maxLis;
}

// 5. OPTIMAL TIME — BINARY SEARCH (Patience Sorting)
// Time Complexity:  O(n log n) — binary search for each of the n elements
// Space Complexity: O(n) — auxiliary tails vector (gives length only, not sequence)

int lengthOfLISBinarySearch(vector<int>& nums) {
    // minTail[len - 1] = smallest ending element of an increasing subsequence of length 'len'
    vector<int> minTail;

    for (int num : nums) {
        // Find the first index in minTail where minTail[idx] >= num
        int idx = lower_bound(minTail.begin(), minTail.end(), num) - minTail.begin();

        if (idx == minTail.size()) {
            // 'num' is larger than all existing tails -> extends the longest subsequence
            minTail.push_back(num);
        } else {
            // Replace with 'num' to keep the tail as small as possible for future elements
            minTail[idx] = num;
        }
    }

    return minTail.size();
}

int main() {
    vector<int> nums = {10, 9, 2, 5, 3, 7, 101, 18};

    cout << "Recursion:        " << lengthOfLISRec(nums) << "\n";
    cout << "Memoization:      " << lengthOfLISMemo(nums) << "\n";
    cout << "Tabulation:       " << lengthOfLISTab(nums) << "\n";
    cout << "Space Opt (2x1D): " << lengthOfLISOpt(nums) << "\n";
    cout << "Space Opt (1x1D): " << lengthOfLISClean(nums) << "\n";
    cout << "Binary Search:    " << lengthOfLISBinarySearch(nums) << "\n";

    return 0;
}