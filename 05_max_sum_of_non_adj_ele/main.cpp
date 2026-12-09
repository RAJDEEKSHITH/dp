#include<iostream>
#include <vector>


int nonAdjacent(std::vector<int>& nums, int idx) {
    if(idx == 0) return nums[idx];
    if(idx < 0) return 0;
    int pick = nums[idx] + nonAdjacent(nums, idx -2);
    int not_pick = nonAdjacent(nums, idx-1);
    return std::max(pick,not_pick);
}

int nonAdjacentMemo(std::vector<int>& nums, int idx, std::vector<int>& dp){
    if(idx == 0) return nums[idx];
    if(idx < 0) return 0;
    if(dp[idx] != -1) return dp[idx];
    int pick = nums[idx] + nonAdjacent(nums, idx -2);
    int not_pick = nonAdjacent(nums, idx-1);
    return dp[idx] = std::max(pick,not_pick);
}

int nonAdjacentTab(std::vector<int>& nums){
    int n = nums.size();
    std::vector<int> dp(nums.size(),-1);
    dp[0] = nums[0];
    for(int idx = 1; idx < n; idx++) {
        int not_pick = dp[idx-1];
        int pick = INT_MIN;
        if(idx > 1) {
            pick = nums[idx] + dp[idx -2];
        }
        dp[idx] = std::max(pick,not_pick);
    }
    
    return dp[n-1];
}

int nonAdjacentOPT(std::vector<int>& nums){
    int n = nums.size();
    std::vector<int> dp(nums.size(),-1);
    int prev1 = nums[0];
    int prev2 = 0;
    for(int idx = 1; idx < n; idx++) {
        int not_pick = prev1;
        int pick = INT_MIN;
        if(idx > 1) {
            pick = nums[idx] + prev2;
        }
        prev2 = prev1;
        prev1 = std::max(pick,not_pick);
    }
    
    return prev1;
}

int main() {
    std::vector<int> nums = {2, 1, 4, 9};
    std::vector<int> dp(nums.size(),-1);
    std::cout<<nonAdjacent(nums,nums.size()-1)<<"\n";
    std::cout<<nonAdjacentMemo(nums, nums.size()-1, dp)<<"\n";
    std::cout<<nonAdjacentTab(nums)<<"\n";
    std::cout<<nonAdjacentOPT(nums)<<"\n";
    return 0;
}