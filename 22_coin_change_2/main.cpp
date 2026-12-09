#include <bits/stdc++.h>

using namespace std;

int solveRec(int idx,  int amount, vector<int>& coins){
    if(amount < 0) return 0;
    if(amount == 0) return 0;
    if(idx == 0) {
        if(amount % coins[idx] == 0) return 1;
        else return 0;
    }

    int pick = 0;
    if(coins[idx] <= amount && amount - coins[idx] >= 0) {
        pick = 1 + solveRec(idx, amount - coins[idx], coins);
    }
    int notPick = solveRec(idx - 1, amount, coins);
    return pick + notPick;
}

int changeRec(vector<int>& coins, int amount, int n) {
    int ans = solveRec(n - 1, amount, coins);
    return (ans >= 1e9) ? -1 : ans;
}

int main() {
    vector<int> coins = {1, 2, 5};
    int amount = 5;
    cout<<changeRec(coins, amount, coins.size())<<"\n";
    return 0;
}