#include <bits/stdc++.h>

using namespace std;

// f(idx) -> maximum amount of money robber can loot till idx without altering police
// 1. Recursion
// TC: O(2^n)
// SC:
int solveRec(int idx, int start, const vector<int>& money) {
    if (idx < start) return 0;
    if (idx == start) return money[start];
    int pick = money[idx] + solveRec(idx - 2, start, money);
    int notPick = solveRec(idx - 1, start, money);
    return max(pick, notPick);
}

int houseRobberRec(const vector<int>& money) {
    int n = money.size();
    if (n == 0) return 0;
    if (n == 1) return money[0];
    return max(solveRec(n - 2, 0, money), solveRec(n - 1, 1, money));
}

int solveMemo(int idx, int start, const vector<int>& money, vector<int>& dp) {
    if (idx < start) return 0;
    if (idx == start) return money[start];
    if(dp[idx] != -1) return dp[idx];
    int pick = money[idx] + solveMemo(idx - 2, start, money, dp);
    int notPick = solveMemo(idx - 1, start, money, dp);
    return dp[idx] = max(pick, notPick);
}

int houseRobberMemo(const vector<int>& money) {
    int n = money.size();
    if (n == 0) return 0;
    if (n == 1) return money[0];

    vector<int> dp(n, -1);
    int case1 = solveMemo(n - 2, 0, money, dp);

    fill(dp.begin(), dp.end(), -1); // Reset cache for the new 'start' boundary
    int case2 = solveMemo(n - 1, 1, money, dp);

    return max(case1, case2);
}

int solveTab(int start, int end, const vector<int>& money) {
    int len = end - start + 1;
    vector<int> dp(len, 0);

    dp[0] = money[start];
    for (int i = 1; i < len; i++) {
        int pick = money[start + i] + (i > 1 ? dp[i - 2] : 0);
        int notPick = dp[i - 1];
        dp[i] = max(pick, notPick);
    }

    return dp[len - 1];
}

int houseRobberTab(const vector<int>& money) {
    int n = money.size();
    if (n == 0) return 0;
    if (n == 1) return money[0];

    return max(solveTab(0, n - 2, money), solveTab(1, n - 1, money));
}

int main() {
    vector<int> money = {2, 1, 4, 9};
    cout<<houseRobberRec(money)<<"\n";
    cout<<houseRobberMemo(money)<<"\n";
    cout<<houseRobberTab(money)<<"\n";
    return 0;
}