#include <bits/stdc++.h>

using namespace std;

// Recursion
// TC:
// SC:
int fib(int n) {
    if (n <= 1) {
        return n;
    }
    return fib(n-1) + fib(n-2);
}

// Memoization
// TC:
// SC:
int fibDP1(int n, vector<int> &dp) {
    if(n <= 1) {
        return n;
    }
    int prev1 = 0, prev2 = 0;
    if(dp[n-1] != -1) {
        prev1 = dp[n-1];
    } else {
        prev1 = fibDP1(n-1,dp);
    }
    if(dp[n-2] != -1) {
        prev2 = dp[n-2];
    } else {
        prev2 = fibDP1(n-2,dp);
    }
    dp[n] = prev1 + prev2;
    return prev1 + prev2;
    
}

// Memoziation(prefer this)
// TC:
// SC:
int fibDP2(int n, vector<int> &dp) {
    if(n <= 1) {
        return n;
    }
    if(dp[n] != -1) {
        return dp[n];
    }
    dp[n] = fibDP2(n-1,dp) + fibDP2(n-2,dp);
    return dp[n];
}

int fibDP3(int n, vector<int> &dp) {
    if(n == 0 || n == 1) return n;
    dp[0] = 0;
    dp[1] = 1;
    for(int i = 2; i <= n; i++) {
        dp[i] = dp[i-1] + dp[i-2];
    }
    return dp[n];
}

int fibOPT(int n) {
    if(n == 0 || n == 1) return n;
    int prev2 = 0;
    int prev1 = 1;
    for(int i = 2; i <= n; i++) {
        int curr = prev1 + prev2;
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}


int main() {
    int n = 7;
    vector<int> dp(n + 1, -1);
    cout<<fibOPT(n);

    return 0;
}