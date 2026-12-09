#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// f(idx) meaning :- Returns the maximum non-adjacent sum from index 0 to idx

// 1. Recursion
// TC: O(2^n) -> Two choices (pick / notPick) at every index
// SC: O(n)   -> Auxiliary recursion stack space
int solveRec(int idx, const vector<int>& nums) {
    if (idx < 0) return 0;
    if (idx == 0) return nums[0];

    int pick = nums[idx] + solveRec(idx - 2, nums);
    int notPick = 0 + solveRec(idx - 1, nums);

    return max(pick, notPick);
}

int maxNonAdjacentRec(const vector<int>& nums) {
    int n = nums.size();
    if (n == 0) return 0;
    return solveRec(n - 1, nums);
}

// 2. Memoization (Top-Down DP)
// TC: O(n) -> Each index from 0 to n-1 is computed once
// SC: O(n) + O(n) -> DP array + Recursion stack space
int solveMemo(int idx, const vector<int>& nums, vector<int>& dp) {
    if (idx < 0) return 0;
    if (idx == 0) return nums[0];
    if (dp[idx] != -1) return dp[idx];

    int pick = nums[idx] + solveMemo(idx - 2, nums, dp);
    int notPick = 0 + solveMemo(idx - 1, nums, dp);

    return dp[idx] = max(pick, notPick);
}

int maxNonAdjacentMemo(const vector<int>& nums) {
    int n = nums.size();
    if (n == 0) return 0;
    vector<int> dp(n, -1);
    return solveMemo(n - 1, nums, dp);
}

// 3. Tabulation (Bottom-Up DP)
// TC: O(n) -> Single pass through the array
// SC: O(n) -> DP array only (no recursion stack)
int maxNonAdjacentTab(const vector<int>& nums) {
    int n = nums.size();
    if (n == 0) return 0;

    vector<int> dp(n, 0);
    dp[0] = nums[0];

    for (int idx = 1; idx < n; idx++) {
        // At idx == 1, picking nums[1] gives nums[1] + 0
        int pick = nums[idx] + (idx > 1 ? dp[idx - 2] : 0);
        int notPick = 0 + dp[idx - 1];

        dp[idx] = max(pick, notPick);
    }

    return dp[n - 1];
}

// 4. Space Optimization (Optimal for Interviews & OA)
// TC: O(n) -> Single pass through the array
// SC: O(1) -> Only two state variables used
int maxNonAdjacentOpt(const vector<int>& nums) {
    int n = nums.size();
    if (n == 0) return 0;

    int prev1 = nums[0]; // Represents dp[idx - 1]
    int prev2 = 0;       // Represents dp[idx - 2]

    for (int idx = 1; idx < n; idx++) {
        int pick = nums[idx] + prev2;
        int notPick = 0 + prev1;

        int curr = max(pick, notPick);
        prev2 = prev1;
        prev1 = curr;
    }

    return prev1;
}

int main() {
    vector<int> nums = {2, 1, 4, 9};
    cout << "Recursion:  " << maxNonAdjacentRec(nums) << "\n";
    cout << "Memoization:" << maxNonAdjacentMemo(nums) << "\n";
    cout << "Tabulation: " << maxNonAdjacentTab(nums) << "\n";
    cout << "Optimal:    " << maxNonAdjacentOpt(nums) << "\n";

    // Edge case test: idx = 1 is optimal
    vector<int> edge = {2, 10};
    cout << "Edge {2,10}: " << maxNonAdjacentOpt(edge) << "\n"; // Outputs 10

    return 0;
}