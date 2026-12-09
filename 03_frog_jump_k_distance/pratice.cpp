#include <bits/stdc++.h>

using namespace std;

// 1. Recursion
// TC: O(k^n)
// SC: O(n) -> Recursion stack space
int solveRec(int i, const vector<int>& h, int k) {
    if (i == 0) return 0;

    int minCost = INT_MAX;
    for (int j = 1; j <= k; j++) {
        if (i - j >= 0) {
            int cost = solveRec(i - j, h, k) + abs(h[i] - h[i - j]);
            minCost = min(minCost, cost);
        }
    }
    return minCost;
}

int frogJumpKRec(const vector<int>& h, int k) {
    return solveRec(h.size() - 1, h, k);
}

// 2. Memoization (Top-Down DP)
// TC: O(n * k) -> n states, each loops k times
// SC: O(n) + O(n) -> DP array + Recursion stack space
int solveMemo(int i, const vector<int>& h, int k, vector<int>& dp) {
    if (i == 0) return 0;
    if (dp[i] != -1) return dp[i]; // Return cached result

    int minCost = INT_MAX;
    for (int j = 1; j <= k; j++) {
        if (i - j >= 0) {
            int cost = solveMemo(i - j, h, k, dp) + abs(h[i] - h[i - j]);
            minCost = min(minCost, cost);
        }
    }
    return dp[i] = minCost; // Save and return
}

int frogJumpKMemo(const vector<int>& h, int k) {
    int n = h.size();
    vector<int> dp(n, -1);
    return solveMemo(n - 1, h, k, dp);
}

// 3. Tabulation (Bottom-Up DP)
// TC: O(n * k)
// SC: O(n) -> DP array only (no recursion stack)
int frogJumpKTab(const vector<int>& h, int k) {
    int n = h.size();
    vector<int> dp(n, 0);
    dp[0] = 0;

    for (int i = 1; i < n; i++) {
        int minCost = INT_MAX;
        for (int j = 1; j <= k; j++) {
            if (i - j >= 0) {
                int cost = dp[i - j] + abs(h[i] - h[i - j]);
                minCost = min(minCost, cost);
            }
        }
        dp[i] = minCost;
    }
    return dp[n - 1];
}

// 4. Space Optimization (Circular Buffer)
// TC: O(n * min(n, k))
// SC: O(min(n, k))
int frogJumpKOpt(const vector<int>& heights, int k) {
    int n = heights.size();
    int cap = min(n, k); // Prevents allocating more than n if k > n
    vector<int> dp(cap, 0);
    dp[0] = 0;

    for (int idx = 1; idx < n; idx++) {
        int minCost = INT_MAX;
        // Stop early as soon as idx - j < 0
        for (int j = 1; j <= k && idx - j >= 0; j++) {
            int jumpCost = dp[(idx - j) % cap] + abs(heights[idx] - heights[idx - j]);
            minCost = min(minCost, jumpCost);
        }
        dp[idx % cap] = minCost;
    }

    return dp[(n - 1) % cap];
}

// method -2 
int frogJumpKOptEasy(const vector<int>& heights, int k) {
    int n = heights.size();
    vector<int> window; // Stores only the last k answers
    window.push_back(0); // Answer for idx = 0

    for (int idx = 1; idx < n; idx++) {
        int minCost = INT_MAX;
        int wSize = window.size();

        // Look backward through our small window (j = 1 to k)
        for (int j = 1; j <= wSize; j++) {
            int prevAns = window[wSize - j]; // j steps back in the window
            int jumpCost = prevAns + abs(heights[idx] - heights[idx - j]);
            minCost = min(minCost, jumpCost);
        }

        window.push_back(minCost); // Save current answer

        // Keep window size at most k by removing the oldest front element
        if (window.size() > k) {
            window.erase(window.begin());
        }
    }

    return window.back();
}

int main() {
    vector<int> heights = {2, 1, 3, 5, 4};
    int k = 3;
    cout<<frogJumpKRec(heights, k)<<"\n";
    cout<<frogJumpKMemo(heights, k)<<"\n";
    cout<<frogJumpKTab(heights, k)<<"\n";
    return 0;
}