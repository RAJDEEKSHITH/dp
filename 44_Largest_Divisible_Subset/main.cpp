#include <bits/stdc++.h>
using namespace std;

/*

 * LeetCode 368: Longest Divisible Subset (LDS)
 * --------------------------------------------
 * Given a set of distinct positive integers nums, return the largest subset
 * such that every pair (answer[i], answer[j]) satisfies:
 * answer[i] % answer[j] == 0 or answer[j] % answer[i] == 0.
 *
 * Example 1: nums = [1, 2, 3]    -> Output: [1, 2] or [1, 3]
 * Example 2: nums = [1, 2, 4, 8] -> Output: [1, 2, 4, 8]
 
 */


// LONGEST DIVISIBLE SUBSET — SORT + 1D DP + PARENT BACKTRACKING
// Time Complexity:  O(n log n + n^2) = O(n^2) — sorting + two nested loops
// Space Complexity: O(n) — dp, parentIdx, and result vector

vector<int> largestDivisibleSubset(vector<int>& nums) {
    int n = nums.size();
    if (n == 0) return {};

    // Step 1: Sort so divisibility becomes transitive (a | b and b | c => a | c)
    sort(nums.begin(), nums.end());

    // dp[idx] = length of longest divisible subset ending at idx
    // parentIdx[idx] = previous index in the subset (-1 means start of subset)
    vector<int> dp(n, 1), parentIdx(n, -1);
    int maxLen = 1;
    int lastIdx = 0;

    // Step 2: Identical to Print LIS, replacing '<' with '% == 0'
    for (int idx = 0; idx < n; idx++) {
        for (int prevIdx = 0; prevIdx < idx; prevIdx++) {
            if (nums[idx] % nums[prevIdx] == 0 && 1 + dp[prevIdx] > dp[idx]) {
                dp[idx] = 1 + dp[prevIdx];
                parentIdx[idx] = prevIdx;
            }
        }
        if (dp[idx] > maxLen) {
            maxLen = dp[idx];
            lastIdx = idx;
        }
    }

    // Step 3: Backtrack from lastIdx using parentIdx
    vector<int> subsetSeq;
    while (lastIdx != -1) {
        subsetSeq.push_back(nums[lastIdx]);
        lastIdx = parentIdx[lastIdx];
    }

    reverse(subsetSeq.begin(), subsetSeq.end());
    return subsetSeq;
}

int main() {
    vector<int> nums = {1, 16, 7, 8, 4};
    vector<int> res = largestDivisibleSubset(nums);

    cout << "Subset Size: " << res.size() << "\n";
    cout << "Subset Elements: ";
    for (int val : res) {
        cout << val << " ";
    }
    cout << "\n"; // Output: 1 4 8 16

    return 0;
}