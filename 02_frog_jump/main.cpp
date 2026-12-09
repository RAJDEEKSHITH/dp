#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int f(int idx, vector<int>& heights) {
        if(idx == 0) {
            return 0;
        }
        int left = f(idx-1, heights) + abs(heights[idx-1]-heights[idx]);
        int right = INT_MAX;
        if(idx > 1) {
        right = f(idx-2, heights) + abs(heights[idx-2]-heights[idx]);
        }
        return min(left ,right);
}

int frogJump(vector<int>& heights) {
    return f(heights.size()-1, heights);
}

int fMemo(int idx, vector<int>& heights, vector<int>& dp) {
        if(idx == 0) {
            return 0;
        }
        if(dp[idx] != -1) return dp[idx];
        int left = fMemo(idx-1, heights, dp) + abs(heights[idx-1]-heights[idx]);
        int right = INT_MAX;
        if(idx > 1) {
        right = fMemo(idx-2, heights, dp) + abs(heights[idx-2]-heights[idx]);
        }
        return dp[idx] = min(left ,right);
}

int fTab(vector<int>& heights) {
    int n = heights.size();
    vector<int> dp(heights.size() + 1,-1);
    dp[0] = 0;
    for(int idx = 1; idx < n; idx++) {
        int fs = dp[idx-1] + abs(heights[idx-1] - heights[idx]);
        int ss = INT_MAX;
        if(idx > 1) {
            ss = dp[idx-2] + abs(heights[idx-2] - heights[idx]);
        }
        dp[idx] = min(fs,ss);
    }
    return dp[n-1];
}

int fOPT(vector<int>& heights) {
    int n = heights.size();
    int prev1 = 0;
    int prev2 = 0;
    for(int idx = 1; idx < n; idx++) {
        int fs = prev1 + abs(heights[idx-1] - heights[idx]);
        int ss = INT_MAX;
        if(idx > 1) {
            ss = prev2 + abs(heights[idx-2] - heights[idx]);
        }
        prev2 = prev1;
        prev1 = min(fs,ss);
    }
    return prev1;
}

int main() {
    vector<int> heights = {30,10,60,10,60,50};
    vector<int> dp(heights.size() + 1,-1);
    cout<<frogJump(heights)<<"\n";
    cout<<fMemo(heights.size() - 1, heights, dp )<<"\n";
    cout<<fTab(heights)<<"\n";
    cout<<fOPT(heights)<<"\n";
    return 0;
}