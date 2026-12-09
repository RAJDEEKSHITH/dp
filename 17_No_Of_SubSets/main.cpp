#include <bits/stdc++.h>

using namespace std;

int fRecursive(int idx, vector<int>& nums, int sum){
    if(sum == 0) return 1;
    if(idx == 0) return (nums[0] == sum);

    int notTake = fRecursive(idx-1,nums,sum);
    int take = 0;
    if(nums[idx] <= sum) {
        take = fRecursive(idx-1, nums, sum-nums[idx]);
    }
    return notTake + take;
}

int findWaysRecursive(vector<int>& nums, int sum) {
    return fRecursive(nums.size()-1, nums, sum);
}
// Memoization
// SC :
// TC :
int fMemo(int idx, vector<int>& nums, int sum,vector<vector<int>>& dp){
    if(sum == 0) return 1;
    if(idx == 0) return (nums[0] == sum);
    if(dp[idx][sum] != -1) return dp[idx][sum];
    int notTake = fMemo(idx-1,nums,sum, dp);
    int take = 0;
    if(nums[idx] <= sum) {
        take = fMemo(idx-1, nums, sum-nums[idx], dp);
    }
    return dp[idx][sum] = notTake + take;
}

int findWaysMemo(vector<int>& nums, int sum) {
    int n = nums.size();
    vector<vector<int>> dp (n-1, vector<int>(sum+1,-1));
    return fMemo(n-1, nums, sum, dp);
}

int main() {
    vector<int> nums = {1,3,2};
    cout<<findWaysRecursive(nums,3)<<"\n";
    return 0;
}