#include <bits/stdc++.h>

using namespace std;

// why greedy fails


// Recursion
// TC:
// SC:
int solveRec(int idx,  int amount, vector<int>& coins){ 
    if(idx == 0) {
        if(amount % coins[idx] == 0) return amount / coins[idx];
        else {
            return 1e9; // why not INT_MAX
        }
    }

    int pick = INT_MAX;
    if(coins[idx] <= amount) {
        pick = 1 + solveRec(idx, amount - coins[idx], coins);
    }
    int notPick = solveRec(idx - 1, amount, coins);
    return min(pick,notPick);
}

int MinimumCoinsRec(vector<int>& coins, int amount, int n) {
    int ans = solveRec(n - 1, amount, coins);
    return (ans >= 1e9) ? -1 : ans;
}


// Memoization
// TC:
// SC:
int solveMemo(int idx,  int amount, vector<int>& coins, vector<vector<int>>& dp){ 
    if(idx == 0) {
        if(amount % coins[idx] == 0) return amount / coins[idx];
        else {
            return 1e9; // why not INT_MAX
        }
    }
    if(dp[idx][amount] != -1) return dp[idx][amount];
    int pick = 1e9;
    if(coins[idx] <= amount) {
        pick = 1 + solveMemo(idx, amount - coins[idx], coins, dp);
    }
    int notPick = solveMemo(idx - 1, amount, coins, dp);
    return dp[idx][amount] = min(pick,notPick);
}

int MinimumCoinsMemo(vector<int>& coins, int amount, int n) {
    vector<vector<int>> dp(n, vector<int>(amount + 1, -1));
    int ans = solveMemo(n - 1, amount, coins, dp);
    return (ans >= 1e9) ? -1 : ans;
}

// Tabulation

int MinimumCoinsTab(int amount, vector<int>& coins){ 
    int n = coins.size();
    vector<vector<int>> dp(n, vector<int>(amount + 1, -1));

    for(int target = 0; target <= amount; target++) {
        if(target % coins[0] == 0) dp[0][target] = target / coins[0];
        else dp[0][target] = 1e9;
    }

    for(int idx = 1; idx < n; idx++) {
        for(int target = 0; target <= amount; target++) {
            int pick = 1e9;
            if(coins[idx] <= target) {
                pick = 1 + dp[idx][target - coins[idx]];
            }
            int notPick = dp[idx - 1][target];
            dp[idx][target] = min(pick,notPick);
        }
    }
    if(dp[n-1][amount] >= 1e9) return -1;
    return dp[n-1][amount];
}

// Space Optimization
// TC:
// SC:
int MinimumCoinsOpt(int amount, vector<int>& coins){ 
    int n = coins.size();
    vector<int> prev(amount + 1, 0);
    vector<int> curr(amount + 1, 0);
    
    for(int target = 0; target <= amount; target++) {
        if(target % coins[0] == 0) prev[target] = target / coins[0];
        else prev[target] = 1e9;
    }

    for(int idx = 1; idx < n; idx++) {
        vector<int> curr(amount + 1, -1);
        for(int target = 0; target <= amount; target++) {
            int pick = 1e9;
            if(coins[idx] <= target) {
                pick = 1 + curr[target - coins[idx]];
            }
            int notPick = 0 + prev[target];
            curr[target] = min(pick,notPick);
        }
        prev = curr;
    }
    if(prev[amount] >= 1e9) return -1;
    return prev[amount];
}

int main() {
    vector<int> coins = {1,2,5};
    int amount = 11;
    cout<<MinimumCoinsRec(coins, amount, coins.size())<<"\n";
    cout<<MinimumCoinsMemo(coins, amount, coins.size())<<"\n";
    cout<<MinimumCoinsTab(amount, coins)<<"\n";
    cout<<MinimumCoinsOpt(amount, coins)<<"\n";
    return 0;
}