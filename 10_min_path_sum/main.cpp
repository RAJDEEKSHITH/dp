#include <bits/stdc++.h>
    
long long minPathSum(int m, int n, std::vector<std::vector<int>>& grid) {
    if(m == 0 && n == 0) return grid[0][0];
    if(m < 0 || n < 0) return INT_MAX;
    long long up = grid[m][n] + minPathSum(m-1, n, grid);
    long long  left = grid[m][n] + minPathSum(m, n-1, grid);
    return std::min(up,left);
}

long long minPathSumRecursive(int m, int n, std::vector<std::vector<int>>& grid) {
    return minPathSum(m-1,n-1,grid);
}

int main() {
    std::vector<std::vector<int>> grid = {{10,8,2},{10,5,100},{1,1,2}};
    std::cout<<minPathSumRecursive(3,3,grid)<<"\n";
    return 0;
}