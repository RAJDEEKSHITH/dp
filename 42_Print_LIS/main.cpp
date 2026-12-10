#include <bits/stdc++.h>
using namespace std;


// PRINT / RECONSTRUCT LIS — 1D DP + PARENT BACKTRACKING (hash)
// Time Complexity:  O(n^2) — two nested loops + O(n) backtracking
// Space Complexity: O(n) — dp, parentIdx (hash), and result vector

vector<int> printLIS(vector<int>& nums) {
    int n = nums.size();
    if (n == 0) return {};

    // dp[idx] = length of LIS ending at idx
    // parentIdx[idx] = previous index in the LIS ending at idx (-1 = start of LIS)
    vector<int> dp(n, 1), parentIdx(n, -1);
    int maxLis = 1;
    int lastIdx = 0;

    for (int idx = 0; idx < n; idx++) {
        for (int prevIdx = 0; prevIdx < idx; prevIdx++) {
            if (nums[prevIdx] < nums[idx] && 1 + dp[prevIdx] > dp[idx]) {
                dp[idx] = 1 + dp[prevIdx];
                parentIdx[idx] = prevIdx;
            }
        }
        if (dp[idx] > maxLis) {
            maxLis = dp[idx];
            lastIdx = idx;
        }
    }

    // Backtrack until lastIdx becomes -1 (no parent)
    vector<int> lisSeq;
    while (lastIdx != -1) {
        lisSeq.push_back(nums[lastIdx]);
        lastIdx = parentIdx[lastIdx];
    }

    reverse(lisSeq.begin(), lisSeq.end());
    return lisSeq;
}

int main() {
    vector<int> nums = {10, 9, 2, 5, 3, 7, 101, 18};
    vector<int> lis = printLIS(nums);

    cout << "LIS Length: " << lis.size() << "\n";
    cout << "LIS Elements: ";
    for (int val : lis) {
        cout << val << " ";
    }
    cout << "\n";

    return 0;
}