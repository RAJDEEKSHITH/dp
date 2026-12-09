#include <bits/stdc++.h>

using namespace std;

// Recursive
// Time Complexity : 𝑂(2^𝑁)
// Space Complexity : O(N)
// f(idx) -> till idx does there exists subsequnce equals target
// why target == 0 return true -> 
bool solveRec(int idx, int target, vector<int>& arr) {
    if( target == 0) return true;
    if( idx == 0 ) return (target == arr[0]);
    bool pick = false;
    if(arr[idx] <= target) {
        pick = solveRec(idx - 1, target - arr[idx], arr);
    }
    bool notPick = solveRec(idx - 1, target, arr);
  
    return pick || notPick;
}

bool subsetSumEqualsKRecursive(int n, int target, vector<int>& arr){
    return solveRec(n-1, target, arr);
}


// Memoization
// Time Complexity : 𝑂(𝑁)
// Space Complexity : O(N) + O(N) 

bool solveMemo(int idx, int target, vector<int>& arr, vector<vector<int>>& dp) {
    if( target == 0) return true;
    if( idx == 0 ) return (target == arr[0]);
    if(dp[idx][target] != -1) return dp[idx][target];
    bool pick = false;
    if(arr[idx] <= target) {
        pick = solveMemo(idx - 1, target - arr[idx], arr, dp);
    }
    bool notPick = solveMemo(idx - 1, target, arr, dp);
  
    return dp[idx][target] = pick || notPick;
}

bool subsetSumEqualsKMemo(int n, int target, vector<int>& arr){
    vector<vector<int>> dp(n, vector<int>(target + 1, -1));
    return solveMemo(n - 1, target, arr, dp);
}

bool subsetSumEqualsKTab(int target, vector<int>& arr){
    int n = arr.size();
    vector<vector<int>> dp(n, vector<int>(target + 1, -1));
    for(int i = 0; i < n; i++) dp[i][0] = true;

    if(arr[0] <= target) {
        dp[0][arr[0]] = true;
    }

    for(int idx = 1; idx < n; ++idx) {
        for(int k = 1; k <= target; ++k) {
            bool pick = false;
            if(arr[idx] <= k) {
                pick = dp[idx - 1][k - arr[idx]];
            }
            bool notPick = dp[idx - 1][k];
            dp[idx][k] = pick || notPick;
        }
    }
    return dp[n-1][target];
}

int main() {
    
    return 0;
}