#include <bits/stdc++.h>

using namespace std;


int fReForward(int idx, vector<int>& heights){
    if(idx == heights.size() - 1) {
        return 0;
    }
    int left = fReForward(idx + 1, heights) + abs(heights[idx] - heights[idx+1]);
    int right = INT_MAX;
    if(idx < heights.size()-2) {
        right = fReForward(idx + 2, heights) + abs(heights[idx] - heights[idx+2]);
    }
    return min(left, right);
}

int frogJumpReForward(vector<int>& heights) {
    return fReForward(0,heights);
}


int fRe(int idx, vector<int>& heights) {
    if(idx == 0) {
        return 0;
    }
    int left = fRe(idx-1, heights) + abs(heights[idx] - heights[idx-1]);
    int right = INT_MAX;
    if(idx > 1) {
        right = fRe(idx-2, heights) + abs(heights[idx] - heights[idx-2]);
    }
    return min(left, right);
}   

int frogJumpRe(int n, vector<int>& heights) {
    return fRe(n-1,heights);
}

// 1. Memoization (Top-Down) - Time: O(n), Space: O(n) + O(n) stack
int fMemo(int idx, const vector<int>& heights, vector<int>& dp) {
    if (idx == 0) return 0;
    if (dp[idx] != -1) return dp[idx];

    int left = fMemo(idx - 1, heights, dp) + abs(heights[idx] - heights[idx - 1]);
    int right = INT_MAX;
    if (idx > 1) {
        right = fMemo(idx - 2, heights, dp) + abs(heights[idx] - heights[idx - 2]);
    }
    return dp[idx] = min(left, right);
}

int frogJumpMemo(int n, const vector<int>& heights) {
    vector<int> dp(n, -1);
    return fMemo(n - 1, heights, dp);
}

// 2. Tabulation (Bottom-Up) - Time: O(n), Space: O(n)
int frogJumpTab(const vector<int>& heights) {
    int n = heights.size();
    vector<int> dp(n, 0);
    dp[0] = 0;

    for (int idx = 1; idx < n; idx++) {
        int left = dp[idx - 1] + abs(heights[idx] - heights[idx - 1]);
        int right = INT_MAX; // Declared fresh on every iteration
        if (idx > 1) {
            right = dp[idx - 2] + abs(heights[idx] - heights[idx - 2]);
        }
        dp[idx] = min(left, right);
    }
    return dp[n - 1];
}

// 3. Space Optimization - Time: O(n), Space: O(1)
int frogJumpOpt(const vector<int>& heights) {
    int n = heights.size();
    int prev1 = 0; // dp[idx - 1]
    int prev2 = 0; // dp[idx - 2]

    for (int idx = 1; idx < n; idx++) {
        int left = prev1 + abs(heights[idx] - heights[idx - 1]);
        int right = INT_MAX;
        if (idx > 1) {
            right = prev2 + abs(heights[idx] - heights[idx - 2]);
        }
        int curr = min(left, right);
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}

int main() {
    vector<int> heights = {2, 1, 3, 5, 4};
    cout<<frogJumpRe(heights.size(), heights)<<"\n";
    cout<<frogJumpMemo(heights.size(), heights)<<"\n";
    cout<<frogJumpTab(heights)<<"\n";
    return 0;
}