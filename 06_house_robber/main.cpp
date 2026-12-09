#include<iostream>
#include <vector>


long long houseRobber(std::vector<int>& money, int idx) {
    if(idx == 0) return money[idx];
    if(idx < 0) return 0;
    long long pick = 1LL * money[idx] + houseRobber(money, idx -2);
    long long not_pick = houseRobber(money, idx-1);
    return std::max(pick,not_pick);
}

long long houseRobberMemo(std::vector<int>& money, int idx, std::vector<long long>& dp){
    if(idx == 0) return money[idx];
    if(idx < 0) return 0;
    if(dp[idx] != -1) return dp[idx];
    long long pick = money[idx] + houseRobberMemo(money, idx -2, dp);
    long long not_pick = houseRobberMemo(money, idx-1, dp);
    return dp[idx] = std::max(pick,not_pick);
}

long long houseRobberTab(std::vector<int>& money){
    int n = money.size();
    std::vector<long long> dp(money.size(),-1);
    dp[0] = money[0];
    for(int idx = 1; idx < n; idx++) {
        long long not_pick = 1LL * dp[idx-1];
        long long pick = LONG_LONG_MIN;
        if(idx > 1) {
            pick = money[idx] + dp[idx -2];
        }
        dp[idx] = std::max(pick,not_pick);
    }
    
    return dp[n-1];
}

long long fun(std::vector<int>& money){
    int n = money.size();
    std::vector<int> dp(money.size(),-1);
    long long prev1 = 1LL * money[0];
    long long prev2 = 0LL;
    for(int idx = 1; idx < n; idx++) {
        int not_pick = prev1;
        int pick = INT_MIN;
        if(idx > 1) {
            pick = money[idx] + prev2;
        }
        prev2 = prev1;
        prev1 = std::max(pick,not_pick);
    }
    
    return prev1;
}

long long houseRobberOPT(std::vector<int>& money){
    int n = money.size();
    std::vector<int> nums1(money.begin(), money.end()-1);
    std::vector<int> nums2(money.begin()+1, money.end());
    return std::max(fun(nums1),fun(nums2));
}


int main() {
    std::vector<int> money = {2, 1, 4, 9};
    std::vector<long long> dp(money.size(),-1);
    std::cout<<houseRobber(money,money.size()-1)<<"\n";
    std::cout<<houseRobberMemo(money, money.size()-1, dp)<<"\n";
    std::cout<<houseRobberTab(money)<<"\n";
    std::cout<<houseRobberOPT(money)<<"\n";
    return 0;
}