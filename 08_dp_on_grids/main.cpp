#include <bits/stdc++.h>

int fRecursive(int m, int n) {
    if(m == 0 && n == 0) return 1;
    if(m < 0 || n < 0) return 0;
    int up = fRecursive(m-1, n);
    int left = fRecursive(m, n-1);
    return up + left;
}

int uniquePathsRecursive(int m, int n) {
    return fRecursive(m-1,n-1);
}

int fMemo(int m, int n, std::vector<std::vector<int>>& dp) {
    if(m == 0 && n == 0) return 1;
    if(m < 0 || n < 0) return 0;
    if(dp[m][n] != -1) return dp[m][n];
    int up = fMemo(m-1, n, dp);
    int left = fMemo(m, n-1, dp);
    return dp[m][n] = up + left;
}

int uniquePathsMemo(int m, int n) {
    std::vector<std::vector<int>> dp(m, std::vector<int>(n,-1));
    return fMemo(m-1, n-1, dp);
}

int uniquePathsTab(int m, int n) {
    std::vector<std::vector<int>> dp(m, std::vector<int>(n, 0));
    dp[0][0] = 1;
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (i == 0 && j == 0) continue;
            int down = (i > 0) ? dp[i - 1][j] : 0;
            int right = (j > 0) ? dp[i][j - 1] : 0;
            dp[i][j] = down + right;
        }
    }
    return dp[m - 1][n - 1];
}


int uniquePathsOPT(int m, int n) {
    std::vector<int> prev(n, 0);
    for (int i = 0; i < m; i++) {
        std::vector<int> curr(n, 0);
        for (int j = 0; j < n; j++) {
            if (i == 0 && j == 0) curr[j] = 1;
            else {
                int down = (i > 0) ? prev[j] : 0;
                int right = (j > 0) ? curr[j - 1] : 0;
                curr[j] = down + right;
            }
        }
        prev = curr;
    }
    return prev[n - 1];
}



int main() {
    int m = 3;
    int n = 3;
    // std::cout<<uniquePathsRecursive(20,20)<<"\n";
    // std::cout<<uniquePathsMemo(m,n)<<"\n";
    // std::cout<<uniquePathsTab(m,n)<<"\n";
    std::cout<<uniquePathsOPT(m,n)<<"\n";
    return 0;
}