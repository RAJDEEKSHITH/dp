#include <bits/stdc++.h>

using namespace std;

// Recursive
// Time Complexity : 𝑂(2^𝑁)
// Space Complexity : O(N)
bool fRecursive(int idx, int target, vector<int>& arr) {
    if( target == 0) return true;
    if( idx == 0 ) return (target == arr[0]);
    bool pick = false;
    if(arr[idx] <= target) {
        pick = fRecursive(idx-1, target-arr[idx], arr);
    }
    bool notPick = fRecursive(idx-1, target, arr);
  
    return pick || notPick;
}

bool subsetSumEqualsKRecursive(int n, int target, vector<int>& arr){
    return fRecursive(n-1, target, arr);
}


// memoization
// Time Complexity: O(N * K)
// Space Complexity: O(N * K) + O(N) auxiliary recursion stack space
bool fMemo(int idx, int target, vector<int>& arr, vector<vector<int>>& dp) {
    if( target == 0) return true;
    if( idx == 0 ) return (target == arr[0]);
    if(dp[idx][target] != -1) return dp[idx][target];
    bool notTake = fMemo(idx - 1, target, arr, dp);
    bool take = false;
    if(arr[idx] <= target) {
        take = fMemo(idx-1, target -arr[idx], arr, dp);
    }
    return dp[idx][target] = notTake || take;
}

bool subsetSumEqualsKMemo(int n, int target, vector<int>& arr){
    vector<vector<int>> dp(n, vector<int>(target+1,-1));
    return fMemo(n-1, target, arr,dp);
}


// Tabulation
// Time Complexity: O(N * K)
// Space Complexity: O(N * K)

bool subsetSumEqualsKTab(int n, int k, vector<int>& arr){
    vector<vector<bool>> dp(n, vector<bool>(k+1,0));
    for(int i = 0; i < n; i++) dp[i][0] = true;
    if (arr[0] <= k) {
        dp[0][arr[0]] = true;
    }
    for(int idx = 1; idx < n; idx++) {
        for(int target = 1; target <= k; target++) {
            bool notTake = dp[idx-1][target];
            bool take = false;
            if(arr[idx] <= target) {
                take = dp[idx-1][target-arr[idx]];
            }
            dp[idx][target] = take || notTake;
        }
    }
    return dp[n-1][k];
}


// Space optimization
// Time Complexity: O(N * K)
// Space Complexity: O(K)
bool subsetSumEqualsKOPT(int n, int k, vector<int>& arr) {
    vector<bool> prev(k + 1, false), curr(k + 1, false);
    prev[0] = curr[0] = true;
    
    if (arr[0] <= k) {
        prev[arr[0]] = true;
    }
    
    for (int idx = 1; idx < n; idx++) {
        for (int target = 1; target <= k; target++) {
            bool notTake = prev[target];
            bool take = false;
            if (arr[idx] <= target) {
                take = prev[target - arr[idx]];
            }
            curr[target] = take || notTake;
        }
        prev = curr;
    }
    return prev[k];
}


int main() {
    vector<int> arr = {1,2,3,4};
    cout<<subsetSumEqualsKRecursive(arr.size(), 4, arr)<<"\n";
    cout<<subsetSumEqualsKMemo(arr.size(), 4, arr)<<"\n";
    cout<<subsetSumEqualsKTab(arr.size(), 4, arr)<<"\n";
    cout<<subsetSumEqualsKOPT(arr.size(), 4, arr)<<"\n";
    return 0;
}