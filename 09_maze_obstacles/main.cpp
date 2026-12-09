#include <bits/stdc++.h>

int fRecursive(int m, int n, std::vector<std::vector<int>>& maze) {
    if(m >= 0 && n >= 0 && maze[m][n] == -1) return 0;
    if(m == 0 && n == 0) return 1;
    if(m < 0 || n < 0) return 0;
    int up = fRecursive(m-1, n, maze);
    int left = fRecursive(m, n-1, maze);
    return up + left;
}

int uniquePathsRecursive(int m, int n, std::vector<std::vector<int>>& maze) {
    return fRecursive(m-1,n-1, maze);
}

int fMemo(int m, int n, std::vector<std::vector<int>>& dp, std::vector<std::vector<int>>& maze) {
    if(m >= 0 && n >= 0 && maze[m][n] == -1) return 0;
    if(m == 0 && n == 0) return 1;
    if(m < 0 || n < 0) return 0;
    if(dp[m][n] != -1) return dp[m][n];
    int up = fMemo(m-1, n, dp, maze);
    int left = fMemo(m, n-1, dp, maze);
    return dp[m][n] = up + left;
}

int uniquePathsMemo(int m, int n, std::vector<std::vector<int>>& maze) {
    std::vector<std::vector<int>> dp(m, std::vector<int>(n,-1));
    return fMemo(m-1, n-1, dp, maze);
}

int uniquePathsTab(int m, int n, std::vector<std::vector<int>>& maze) {
    std::vector<std::vector<int>> dp(m, std::vector<int>(n, 0));
    
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if(maze[i][j] == -1) dp[i][j] = 0;
            else if (i == 0 && j == 0) dp[0][0] = 1;
            else {
                int down = (i > 0) ? dp[i - 1][j] : 0;
                int right = (j > 0) ? dp[i][j - 1] : 0;
                dp[i][j] = down + right;
            }
        }
    }
    return dp[m - 1][n - 1];
}


int uniquePathsOPT(int m, int n, std::vector<std::vector<int>>& maze) {
    std::vector<int> prev(n, 0);
    for (int i = 0; i < m; i++) {
        std::vector<int> curr(n, 0);
        for (int j = 0; j < n; j++) {
            if(maze[i][j] == -1) curr[j] = 0;
            else if (i == 0 && j == 0) curr[j] = 1;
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
    std::vector<std::vector<int>> maze = {{0,0,0},{0,-1,0},{0,0,0}};
    // std::cout<<uniquePathsRecursive(20,20)<<"\n";
    // std::cout<<uniquePathsMemo(m,n, maze)<<"\n";
    std::cout<<uniquePathsTab(m,n, maze)<<"\n";
    std::cout<<uniquePathsOPT(m,n, maze)<<"\n";
    return 0;
}